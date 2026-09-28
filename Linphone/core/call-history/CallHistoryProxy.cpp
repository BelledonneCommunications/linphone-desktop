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

#include "CallHistoryProxy.hpp"
#include "CallHistoryGui.hpp"
#include "CallHistoryList.hpp"
#include "core/App.hpp"

DEFINE_ABSTRACT_OBJECT(CallHistoryProxy)

CallHistoryProxy::CallHistoryProxy(QObject *parent) : LimitProxy(parent) {
	mHistoryList = CallHistoryList::create();
	if (!App::getInstance()->getCallHistoryList()) {
		mHistoryList = CallHistoryList::create();
		App::getInstance()->setCallHistoryList(mHistoryList);
	}
	mHistoryList = App::getInstance()->getCallHistoryList();
	connect(mHistoryList.get(), &CallHistoryList::listAboutToBeReset, this, &CallHistoryProxy::listAboutToBeReset);
	setSourceModels(new SortFilterList(mHistoryList.get(), Qt::DescendingOrder));
	connect(this, &CallHistoryProxy::filterTypeChanged, this, [this] { invalidateFilter(); });
	connect(this, &CallHistoryProxy::filterTextChanged, this, [this] { invalidateFilter(); });
	connect(App::getInstance(), &App::currentDateChanged, this, [this] { emit mHistoryList->lUpdate(); });
}

CallHistoryProxy::~CallHistoryProxy() {
}

void CallHistoryProxy::removeAllEntries() {
	mHistoryList->removeAllEntries();
}

void CallHistoryProxy::removeEntriesWithFilter(QString filter) {
	mHistoryList->removeEntriesWithFilter(filter);
}

void CallHistoryProxy::reload() {
	emit mHistoryList->lUpdate();
}

bool CallHistoryProxy::containsUserAddress(QString address) {
	return mHistoryList->containsUserAddress(address);
}

//------------------------------------------------------------------------------------------

bool CallHistoryProxy::SortFilterList::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const {
	bool matchText = mFilterText.isEmpty() || mFilterText == "*";
	bool matchType = mFilterType != int(CallHistoryProxy::CallHistoryFiltering::Missed);
	if (matchText && matchType) return true;

	auto callLog = getItemAtSource<CallHistoryList, CallHistoryCore>(sourceRow);
	if (!callLog) return false;
	if (!matchType) matchType = callLog->mIsMissed;
	if (matchType && !matchText) {
		QRegularExpression search(QRegularExpression::escape(mFilterText),
		                          QRegularExpression::CaseInsensitiveOption |
		                              QRegularExpression::UseUnicodePropertiesOption);
		matchText = callLog->mDisplayName.contains(search) || callLog->mRemoteAddress.contains(search);
	}
	return matchType && matchText;
}

bool CallHistoryProxy::SortFilterList::lessThan(const QModelIndex &sourceLeft, const QModelIndex &sourceRight) const {
	return sourceLeft.row() < sourceRight.row();
}
