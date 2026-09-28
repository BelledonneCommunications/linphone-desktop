/*
 * Copyright (c) 2010-2024 Belledonne Communications SARL.
 *
 * This file is part of linphone-desktop
 * (see https://www.linphone.org).
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "CallHistoryList.hpp"
#include "CallHistoryGui.hpp"
#include "core/App.hpp"
#include "model/object/VariantObject.hpp"
#include "model/tool/ToolModel.hpp"
#include <QSharedPointer>
#include <linphone++/linphone.hh>

// =============================================================================

DEFINE_ABSTRACT_OBJECT(CallHistoryList)

QSharedPointer<CallHistoryList> CallHistoryList::create() {
	auto model = QSharedPointer<CallHistoryList>(new CallHistoryList(), &QObject::deleteLater);
	model->moveToThread(App::getInstance()->thread());
	model->setSelf(model);
	return model;
}

QSharedPointer<CallHistoryCore>
CallHistoryList::createCallHistoryCore(const std::shared_ptr<linphone::CallLog> &callLog) {
	auto callHistoryCore = CallHistoryCore::create(callLog);
	return callHistoryCore;
}

CallHistoryList::CallHistoryList(QObject *parent) : ListProxy(parent) {
	mustBeInMainThread(getClassName());
	App::getInstance()->mEngine->setObjectOwnership(this, QQmlEngine::CppOwnership);
}

CallHistoryList::~CallHistoryList() {
	mustBeInMainThread("~" + getClassName());
	mModelConnection = nullptr;
}

void CallHistoryList::setSelf(QSharedPointer<CallHistoryList> me) {
	mModelConnection = SafeConnection<CallHistoryList, CoreModel>::create(me, CoreModel::getInstance());

	mModelConnection->makeConnectToCore(&CallHistoryList::lUpdate, [this](bool signalReset) {
		mustBeInMainThread(log().arg(Q_FUNC_INFO) + "lUpdate");
		if (signalReset) emit listAboutToBeReset();
		mModelConnection->invokeToModel([this]() {
			mustBeInLinphoneThread(Q_FUNC_INFO);
			// Avoid copy to lambdas
			QList<QSharedPointer<CallHistoryCore>> *callLogs = new QList<QSharedPointer<CallHistoryCore>>();
			std::list<std::shared_ptr<linphone::CallLog>> linphoneCallLogs;
			if (auto account = CoreModel::getInstance()->getCore()->getDefaultAccount()) {
				linphoneCallLogs = account->getCallLogs();
			}
			for (auto it : linphoneCallLogs) {
				auto model = createCallHistoryCore(it);
				toConnect(model.get());
				callLogs->push_front(model);
			}
			mModelConnection->invokeToCore([this, callLogs]() {
				mustBeInMainThread(log().arg(Q_FUNC_INFO));
				beginResetModel();
				mList.clear();
				for (auto &item : *callLogs) {
					mList.append(item);
				}
				endResetModel();
				delete callLogs;
			});
		});
	});
	mModelConnection->makeConnectToModel(&CoreModel::defaultAccountChanged,
	                                     [this]() { mModelConnection->invokeToCore([this]() { lUpdate(); }); });
	mModelConnection->makeConnectToModel(
	    &CoreModel::callLogUpdated,
	    [this](const std::shared_ptr<linphone::Core> &core, const std::shared_ptr<linphone::CallLog> &callLog) {
		    if (!callLog->getLocalAddress()->weakEqual(
		            CoreModel::getInstance()->getCore()->getDefaultAccount()->getParams()->getIdentityAddress())) {
			    lInfo() << "call log does not refer to current account, return";
			    return;
		    }
		    mModelConnection->invokeToCore([this]() { lUpdate(false); });
		    // auto callLogCore = createCallHistoryCore(callLog);
		    // mModelConnection->invokeToCore([this, callLogCore]() {
		    //     auto oldLog = std::find_if(mList.begin(), mList.end(), [callLogCore](QSharedPointer<QObject> log)
		    //     {
		    // 	    return (callLogCore)->mCallId == log.objectCast<CallHistoryCore>()->mCallId;
		    //     });
		    //     toConnect(callLogCore.get());
		    //     if (oldLog == mList.end()) { // New
		    // 	    prepend(callLogCore);
		    //     } else { // Update (status, duration, etc …)
		    // 	    replace(oldLog->objectCast<CallHistoryCore>(), callLogCore);
		    //     }
		    // });
	    });
	mModelConnection->makeConnectToCore(&CallHistoryList::lRemoveEntriesForAddress, [this](QString address) {
		mModelConnection->invokeToModel([this, address]() {
			auto core = CoreModel::getInstance()->getCore();
			if (auto account = core->getDefaultAccount()) {
				auto linAddress = ToolModel::interpretUrl(address);
				if (linAddress) {
					auto accountAddress = account->getParams() ? account->getParams()->getIdentityAddress() : nullptr;
					if (accountAddress)
						for (auto &callLog : core->getCallHistory(linAddress, accountAddress)) {
							core->removeCallLog(callLog);
						}
				}
			}
		});
	});
	mModelConnection->makeConnectToCore(&CallHistoryList::lRemoveAllEntries, [this]() {
		mModelConnection->invokeToModel([this]() {
			if (auto account = CoreModel::getInstance()->getCore()->getDefaultAccount()) {
				account->clearCallLogs();
			}
		});
	});
	emit lUpdate();
}

void CallHistoryList::toConnect(CallHistoryCore *data) {
	connect(data, &CallHistoryCore::removed, this, [this, data]() { ListProxy::remove(data); });
}

void CallHistoryList::removeAllEntries() {
	beginResetModel();
	for (auto it = mList.rbegin(); it != mList.rend(); ++it) {
		auto callHistory = it->objectCast<CallHistoryCore>();
		callHistory->remove();
	}
	mList.clear();
	endResetModel();
	emit lRemoveAllEntries();
}

void CallHistoryList::removeEntriesWithFilter(QString filter) {
	for (auto it = mList.rbegin(); it != mList.rend(); ++it) {
		auto callHistory = it->objectCast<CallHistoryCore>();
		if (callHistory->mDisplayName.contains(filter) || callHistory->mRemoteAddress.contains(filter)) {
			callHistory->remove();
		}
	}
	emit lRemoveEntriesForAddress(filter);
}

void CallHistoryList::remove(const int &row) {
	auto item = mList[row].objectCast<CallHistoryCore>();
	if (item) item->remove();
}

bool CallHistoryList::containsUserAddress(QString address) {
	auto logWithAddress = std::find_if(mList.begin(), mList.end(), [address](QSharedPointer<QObject> log) {
		return log.objectCast<CallHistoryCore>()->mRemoteAddress == address;
	});
	return logWithAddress != mList.end();
}

QVariant CallHistoryList::data(const QModelIndex &index, int role) const {
	int row = index.row();
	if (!index.isValid() || row < 0 || row >= mList.count()) return QVariant();
	if (role == Qt::DisplayRole) {
		return QVariant::fromValue(new CallHistoryGui(mList[row].objectCast<CallHistoryCore>()));
	}
	return QVariant();
}
