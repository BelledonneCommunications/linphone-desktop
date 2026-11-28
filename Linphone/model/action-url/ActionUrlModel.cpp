/*
 * Copyright (c) 2010-2026 Belledonne Communications SARL.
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

#include "ActionUrlModel.hpp"

#include "model/core/CoreModel.hpp"
#include "tool/Utils.hpp"

#include <QCoreApplication>
#include <QDateTime>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPointer>
#include <QUrl>
#include <algorithm>

DEFINE_ABSTRACT_OBJECT(ActionUrlModel)

// =============================================================================

static constexpr int TransferTimeoutMs = 5000;
static constexpr int MissedCallIdsMemory = 20;

const QStringList &ActionUrlModel::eventKeys() {
	static const QStringList keys = {
	    IncomingCall, OutgoingCall, CallConnected, CallEnded,  MissedCall,     CallHold,           CallResume,
	    DndOn,        DndOff,       ForwardOn,     ForwardOff, RegistrationOk, RegistrationFailed, AppReady};
	return keys;
}

const QStringList &ActionUrlModel::placeholders() {
	static const QStringList names = {"event",   "remote",    "remote_uri",     "display_name", "local",    "local_uri",
	                                  "call_id", "direction", "start",          "start_ts",     "end",      "duration",
	                                  "status",  "reason",    "forward_target", "account",      "timestamp"};
	return names;
}

ActionUrlModel *ActionUrlModel::getInstance() {
	static QPointer<ActionUrlModel> instance;
	if (!instance) {
		auto coreModel = CoreModel::getInstance();
		instance = new ActionUrlModel(coreModel ? coreModel.get() : nullptr);
	}
	return instance.data();
}

ActionUrlModel::ActionUrlModel(QObject *parent) : QObject(parent) {
	mustBeInLinphoneThread(getClassName());
	mManager = new QNetworkAccessManager(this);
	mManager->setRedirectPolicy(QNetworkRequest::NoLessSafeRedirectPolicy);
	mManager->setTransferTimeout(TransferTimeoutMs);
}

// -----------------------------------------------------------------------------

static QString addressUsername(const std::shared_ptr<const linphone::Address> &address) {
	return address ? Utils::coreStringToAppString(address->getUsername()) : QString();
}

static QString addressUri(const std::shared_ptr<const linphone::Address> &address) {
	return address ? Utils::coreStringToAppString(address->asStringUriOnly()) : QString();
}

static QString statusToString(linphone::Call::Status status) {
	switch (status) {
		case linphone::Call::Status::Success:
			return "success";
		case linphone::Call::Status::Aborted:
			return "aborted";
		case linphone::Call::Status::Missed:
			return "missed";
		case linphone::Call::Status::Declined:
			return "declined";
		case linphone::Call::Status::EarlyAborted:
			return "early_aborted";
		case linphone::Call::Status::AcceptedElsewhere:
			return "accepted_elsewhere";
		case linphone::Call::Status::DeclinedElsewhere:
			return "declined_elsewhere";
	}
	return QString();
}

QVariantMap ActionUrlModel::callLogParams(const std::shared_ptr<linphone::CallLog> &callLog) {
	QVariantMap params;
	if (!callLog) return params;
	params["remote"] = addressUsername(callLog->getRemoteAddress());
	params["remote_uri"] = addressUri(callLog->getRemoteAddress());
	params["display_name"] = callLog->getRemoteAddress()
	                             ? Utils::coreStringToAppString(callLog->getRemoteAddress()->getDisplayName())
	                             : QString();
	if (auto conferenceInfo = callLog->getConferenceInfo())
		params["display_name"] = Utils::coreStringToAppString(conferenceInfo->getSubject());
	params["local"] = addressUsername(callLog->getLocalAddress());
	params["local_uri"] = addressUri(callLog->getLocalAddress());
	params["account"] = params["local_uri"];
	params["call_id"] = Utils::coreStringToAppString(callLog->getCallId());
	params["direction"] = callLog->getDir() == linphone::Call::Dir::Incoming ? "in" : "out";
	params["status"] = statusToString(callLog->getStatus());
	params["duration"] = QString::number(callLog->getDuration());
	auto start = static_cast<qint64>(callLog->getStartDate());
	if (start > 0) {
		auto startDate = QDateTime::fromSecsSinceEpoch(start);
		params["start"] = startDate.toString(Qt::ISODate);
		params["start_ts"] = QString::number(start);
	}
	return params;
}

QVariantMap ActionUrlModel::callParams(const std::shared_ptr<linphone::Call> &call) {
	if (!call) return QVariantMap();
	QVariantMap params = callLogParams(call->getCallLog());
	// The call itself is more up to date than its log while the call is running.
	if (!call->getCallLog()) {
		params["remote"] = addressUsername(call->getRemoteAddress());
		params["remote_uri"] = addressUri(call->getRemoteAddress());
		params["direction"] = call->getDir() == linphone::Call::Dir::Incoming ? "in" : "out";
	}
	if (params.value("display_name").toString().isEmpty() && call->getRemoteAddress())
		params["display_name"] = Utils::coreStringToAppString(call->getRemoteAddress()->getDisplayName());
	if (params.value("duration").toInt() == 0 && call->getDuration() > 0)
		params["duration"] = QString::number(call->getDuration());
	switch (call->getState()) {
		case linphone::Call::State::End:
		case linphone::Call::State::Error:
		case linphone::Call::State::Released:
			params["end"] = QDateTime::currentDateTime().toString(Qt::ISODate);
			break;
		default:
			// The call log reports a provisional "aborted" status while the call is running.
			params.remove("status");
			break;
	}
	return params;
}

QVariantMap ActionUrlModel::accountParams(const std::shared_ptr<linphone::Account> &account) {
	QVariantMap params;
	if (!account || !account->getParams()) return params;
	auto identity = account->getParams()->getIdentityAddress();
	params["local"] = addressUsername(identity);
	params["local_uri"] = addressUri(identity);
	params["account"] = params["local_uri"];
	return params;
}

QString ActionUrlModel::expand(const QString &urlTemplate, const QVariantMap &params) {
	// Longest names first so that $remote does not eat the beginning of $remote_uri.
	QStringList names = placeholders();
	std::sort(names.begin(), names.end(), [](const QString &a, const QString &b) { return a.size() > b.size(); });
	QString result = urlTemplate;
	for (const auto &name : names) {
		const QString token = '$' + name;
		if (!result.contains(token)) continue;
		const QString value = QString::fromLatin1(QUrl::toPercentEncoding(params.value(name).toString()));
		result.replace(token, value);
	}
	return result;
}

// -----------------------------------------------------------------------------

void ActionUrlModel::trigger(const QString &event, QVariantMap params, bool force) {
	mustBeInLinphoneThread(log().arg(Q_FUNC_INFO));
	auto coreModel = CoreModel::getInstance();
	if (!coreModel || !coreModel->getCore()) return;
	auto config = coreModel->getCore()->getConfig();
	if (!force && !config->getBool(Section, EnabledKey, false)) return;
	const QString urlTemplate =
	    Utils::coreStringToAppString(config->getString(Section, Utils::appStringToCoreString(event), "")).trimmed();
	if (urlTemplate.isEmpty()) return;

	// Missed call can be reported several times by call log updates.
	if (event == MissedCall && !force) {
		const QString callId = params.value("call_id").toString();
		if (!callId.isEmpty()) {
			if (mLastMissedCallIds.contains(callId)) return;
			mLastMissedCallIds.append(callId);
			while (mLastMissedCallIds.size() > MissedCallIdsMemory)
				mLastMissedCallIds.removeFirst();
		}
	}

	params["event"] = event;
	params["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);

	QUrl url(expand(urlTemplate, params), QUrl::StrictMode);
	if (!url.isValid() || (url.scheme() != "http" && url.scheme() != "https")) {
		lWarning() << log().arg("Invalid action URL for event") << event << ":" << url.toString(QUrl::RemoveUserInfo)
		           << url.errorString();
		return;
	}
	send(event, url);
}

void ActionUrlModel::test(const QString &event) {
	QVariantMap params;
	auto now = QDateTime::currentDateTime();
	params["remote"] = "0123456789";
	params["remote_uri"] = "sip:0123456789@example.org";
	params["display_name"] = "Test";
	params["local"] = "100";
	params["local_uri"] = "sip:100@example.org";
	params["account"] = params["local_uri"];
	params["call_id"] = "test-call-id";
	params["direction"] = "in";
	params["start"] = now.addSecs(-42).toString(Qt::ISODate);
	params["start_ts"] = QString::number(now.addSecs(-42).toSecsSinceEpoch());
	params["end"] = now.toString(Qt::ISODate);
	params["duration"] = "42";
	params["status"] = "success";
	params["reason"] = "test";
	params["forward_target"] = "sip:200@example.org";
	trigger(event, params, true);
}

void ActionUrlModel::send(const QString &event, const QUrl &url) {
	const QString safeUrl = url.toString(QUrl::RemoveUserInfo);
	lInfo() << log().arg("Sending action URL for event") << event << ":" << safeUrl;
	QNetworkRequest request(url);
	request.setHeader(QNetworkRequest::UserAgentHeader, QCoreApplication::applicationName() + '/' +
	                                                        QCoreApplication::applicationVersion() +
	                                                        QStringLiteral(" (action-url)"));
	QNetworkReply *reply = mManager->get(request);
	connect(reply, &QNetworkReply::finished, this, [this, reply, event, safeUrl]() {
		const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
		if (reply->error() != QNetworkReply::NoError)
			lWarning() << log().arg("Action URL failed for event") << event << ":" << safeUrl << "-" << status
			           << reply->errorString();
		else lInfo() << log().arg("Action URL done for event") << event << ": HTTP" << status;
		reply->deleteLater();
	});
}
