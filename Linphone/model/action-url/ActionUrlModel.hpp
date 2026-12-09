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

#ifndef ACTION_URL_MODEL_H_
#define ACTION_URL_MODEL_H_

#include "tool/AbstractObject.hpp"

#include <QNetworkAccessManager>
#include <QObject>
#include <QStringList>
#include <QVariantMap>
#include <linphone++/linphone.hh>

// =============================================================================
// Action URLs: HTTP GET requests sent on application events (like Snom phones).
// Configuration is stored in the [action_url] section of the linphone config:
//   enabled=1
//   <event key>=<url template with $placeholders>
// Must be used from the linphone (model) thread.
// =============================================================================

class ActionUrlModel : public QObject, public AbstractObject {
	Q_OBJECT

public:
	static constexpr char Section[] = "action_url";
	static constexpr char EnabledKey[] = "enabled";

	// Event keys.
	static constexpr char IncomingCall[] = "incoming_call";
	static constexpr char OutgoingCall[] = "outgoing_call";
	static constexpr char CallConnected[] = "call_connected";
	static constexpr char CallEnded[] = "call_ended";
	static constexpr char MissedCall[] = "missed_call";
	static constexpr char CallHold[] = "call_hold";
	static constexpr char CallResume[] = "call_resume";
	static constexpr char DndOn[] = "dnd_on";
	static constexpr char DndOff[] = "dnd_off";
	static constexpr char ForwardOn[] = "forward_on";
	static constexpr char ForwardOff[] = "forward_off";
	static constexpr char RegistrationOk[] = "registration_ok";
	static constexpr char RegistrationFailed[] = "registration_failed";
	static constexpr char AppReady[] = "app_ready";

	static const QStringList &eventKeys();
	static const QStringList &placeholders();

	static ActionUrlModel *getInstance();

	// Sends the configured URL of `event` (if any and if action URLs are enabled).
	// `force` ignores the enabled flag (used by the "test" button).
	void trigger(const QString &event, QVariantMap params = QVariantMap(), bool force = false);
	// Sends the configured URL of `event` with sample values.
	void test(const QString &event);

	static QVariantMap callParams(const std::shared_ptr<linphone::Call> &call);
	static QVariantMap callLogParams(const std::shared_ptr<linphone::CallLog> &callLog);
	static QVariantMap accountParams(const std::shared_ptr<linphone::Account> &account);

	// Replaces each $placeholder by its percent-encoded value (empty if unknown).
	static QString expand(const QString &urlTemplate, const QVariantMap &params);

private:
	explicit ActionUrlModel(QObject *parent = nullptr);
	void send(const QString &event, const QUrl &url);

	QNetworkAccessManager *mManager = nullptr;
	QStringList mLastMissedCallIds;

	DECLARE_ABSTRACT_OBJECT
};

#endif
