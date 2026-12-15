/*
 * Copyright (c) 2010-2025 Belledonne Communications SARL.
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

#include "KeyboardShortcuts.hpp"
#include "core/App.hpp"
#include "core/call/CallList.hpp"
#include "model/core/CoreModel.hpp"
#include "model/setting/SettingsModel.hpp"
#include "tool/Utils.hpp"
#include <QGuiApplication>
#include <QKeyEvent>
#include <QKeySequence>
#include <QQuickItem>
#include <linphone++/linphone.hh>

DEFINE_ABSTRACT_OBJECT(KeyboardShortcuts)

std::shared_ptr<KeyboardShortcuts> KeyboardShortcuts::gKeyboardShortcuts;

KeyboardShortcuts::KeyboardShortcuts(QQuickWindow *window) {
	mustBeInMainThread(getClassName());

	mWindow = window;

	// Define shortcuts
	mAcceptCallShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_A), mWindow);
	mDeclineCallShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_D), mWindow);
	mNextWindowShortcut = new QShortcut(QKeySequence(Qt::Key_F6), mWindow);
	mPreviousWindowShortcut = new QShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F6), mWindow);

	// Make some shortcut active for the whole app
	mAcceptCallShortcut->setContext(Qt::ApplicationShortcut);
	mDeclineCallShortcut->setContext(Qt::ApplicationShortcut);
	mNextWindowShortcut->setContext(Qt::ApplicationShortcut);
	mPreviousWindowShortcut->setContext(Qt::ApplicationShortcut);

	// Link shortcuts to action
	QObject::connect(mAcceptCallShortcut, &QShortcut::activated, this, &KeyboardShortcuts::onAcceptCallShortcut);
	QObject::connect(mDeclineCallShortcut, &QShortcut::activated, this, &KeyboardShortcuts::onDeclineCallShortcut);
	QObject::connect(mNextWindowShortcut, &QShortcut::activated, this, [] { focusSiblingWindow(1); });
	QObject::connect(mPreviousWindowShortcut, &QShortcut::activated, this, [] { focusSiblingWindow(-1); });

	mGlobalAcceptCallShortcut = new GlobalShortcut(Qt::Key_A, Qt::ControlModifier | Qt::ShiftModifier, this);
	mGlobalDeclineCallShortcut = new GlobalShortcut(Qt::Key_D, Qt::ControlModifier | Qt::ShiftModifier, this);
	QObject::connect(mGlobalAcceptCallShortcut, &GlobalShortcut::activated, this,
	                 &KeyboardShortcuts::onAcceptCallShortcut);
	QObject::connect(mGlobalDeclineCallShortcut, &GlobalShortcut::activated, this,
	                 &KeyboardShortcuts::onDeclineCallShortcut);
	QObject::connect(qApp, &QCoreApplication::aboutToQuit, this, [this] {
		mGlobalAcceptCallShortcut->setRegistered(false);
		mGlobalDeclineCallShortcut->setRegistered(false);
	});
	checkGlobalShortcuts();
	QObject::connect(App::getInstance(), &App::callsChanged, this, &KeyboardShortcuts::watchCallList);
	watchCallList();

#ifdef Q_OS_WIN
	mContextMenuShortcut = new QShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F10), mWindow);
	mContextMenuShortcut->setContext(Qt::ApplicationShortcut);
	QObject::connect(mContextMenuShortcut, &QShortcut::activated, this, &KeyboardShortcuts::forwardContextMenuKey);
#endif
}

KeyboardShortcuts::~KeyboardShortcuts() {
}

std::shared_ptr<KeyboardShortcuts> KeyboardShortcuts::create(QQuickWindow *window) {
	if (gKeyboardShortcuts) return gKeyboardShortcuts;
	auto model = std::make_shared<KeyboardShortcuts>(window);
	gKeyboardShortcuts = model;
	return model;
}

std::shared_ptr<KeyboardShortcuts> KeyboardShortcuts::getInstance() {
	return gKeyboardShortcuts;
}

// -----------------------------------------------------------------------------
//		Actions callable with the shortcuts
// -----------------------------------------------------------------------------

void KeyboardShortcuts::onAcceptCallShortcut() {
	// Retrieve the first pending call of the call list
	auto callList = App::getInstance()->getCallList();
	auto currentPendingCall = callList->getFirstIncommingPendingCall();
	if (!currentPendingCall.isNull()) {
		lInfo() << "Accept call with shortcut :" << currentPendingCall;
		auto gui = new CallGui(currentPendingCall);
		Utils::openCallsWindow(gui);
		currentPendingCall->lAccept(false);
	}
}

void KeyboardShortcuts::onDeclineCallShortcut() {
	// Retrieve the first pending call of the call list
	auto callList = App::getInstance()->getCallList();
	auto currentPendingCall = callList->getFirstIncommingPendingCall();
	if (!currentPendingCall.isNull()) {
		lInfo() << "Decline call with shortcut :" << currentPendingCall;
		currentPendingCall->lDecline();
	}
}

void KeyboardShortcuts::checkGlobalShortcuts() {
	auto error = mGlobalAcceptCallShortcut->setRegistered(true);
	if (error.isEmpty()) error = mGlobalDeclineCallShortcut->setRegistered(true);
	mGlobalAcceptCallShortcut->setRegistered(false);
	mGlobalDeclineCallShortcut->setRegistered(false);
	App::postModelAsync([error]() {
		auto core = CoreModel::getInstance()->getCore();
		if (!core) return;
		auto config = core->getConfig();
		auto reportedError = Utils::coreStringToAppString(
		    config->getString(SettingsModel::UiSection, "global_shortcuts_reported_error", ""));
		if (reportedError == error) return;
		config->setString(SettingsModel::UiSection, "global_shortcuts_reported_error",
		                  Utils::appStringToCoreString(error));
		if (error.isEmpty()) return;
		App::postCoreAsync([error]() {
			auto window = App::getInstance()->getMainWindow();
			if (!window) return;
			QString message = error == GlobalShortcut::AlreadyUsedError ? tr("global_shortcuts_already_used_message")
			                  : error == GlobalShortcut::WaylandError   ? tr("global_shortcuts_wayland_message")
			                                                            : tr("global_shortcuts_unavailable_message");
			QKeySequence accept(Qt::CTRL | Qt::SHIFT | Qt::Key_A);
			QKeySequence decline(Qt::CTRL | Qt::SHIFT | Qt::Key_D);
			QMetaObject::invokeMethod(window, "showMessageDialog",
			                          Q_ARG(QVariant, tr("global_shortcuts_unavailable_title")),
			                          Q_ARG(QVariant, message.arg(accept.toString(QKeySequence::NativeText))
			                                              .arg(decline.toString(QKeySequence::NativeText))));
		});
	});
}

void KeyboardShortcuts::watchCallList() {
	if (mCallList) mCallList->disconnect(this);
	mCallList = App::getInstance()->getCalls();
	if (mCallList) {
		QObject::connect(mCallList, &CallList::rowsInserted, this, &KeyboardShortcuts::updateGlobalShortcuts);
		QObject::connect(mCallList, &CallList::rowsRemoved, this, &KeyboardShortcuts::updateGlobalShortcuts);
		QObject::connect(mCallList, &CallList::modelReset, this, &KeyboardShortcuts::updateGlobalShortcuts);
		QObject::connect(mCallList, &CallList::callStateChanged, this, &KeyboardShortcuts::updateGlobalShortcuts);
	}
	updateGlobalShortcuts();
}

void KeyboardShortcuts::updateGlobalShortcuts() {
	bool ringing = mCallList && !mCallList->getFirstIncommingPendingCall().isNull();
	if (ringing == mRinging) return;
	mRinging = ringing;
	mGlobalAcceptCallShortcut->setRegistered(ringing);
	mGlobalDeclineCallShortcut->setRegistered(ringing);
}

void KeyboardShortcuts::forwardContextMenuKey() {
	auto window = QGuiApplication::focusWindow();
	if (!window || !mContextMenuShortcut->isEnabled()) return;
	mContextMenuShortcut->setEnabled(false);
	QKeyEvent press(QEvent::KeyPress, Qt::Key_F10, Qt::ShiftModifier);
	QCoreApplication::sendEvent(window, &press);
	QKeyEvent release(QEvent::KeyRelease, Qt::Key_F10, Qt::ShiftModifier);
	QCoreApplication::sendEvent(window, &release);
	mContextMenuShortcut->setEnabled(true);
}

void KeyboardShortcuts::focusSiblingWindow(int step) {
	auto app = App::getInstance();
	QList<QQuickWindow *> windows;
	auto addWindow = [&windows](QQuickWindow *window) {
		if (window && window->isVisible() && !windows.contains(window)) windows.append(window);
	};
	addWindow(app->getMainWindow());
	for (auto window : QGuiApplication::topLevelWindows()) {
		auto quickWindow = qobject_cast<QQuickWindow *>(window);
		if (!quickWindow || (quickWindow->type() != Qt::Window && quickWindow->type() != Qt::Dialog) ||
		    quickWindow->flags().testFlag(Qt::WindowDoesNotAcceptFocus))
			continue;
		addWindow(quickWindow);
	}
	if (windows.size() < 2) return;
	auto current = qobject_cast<QQuickWindow *>(QGuiApplication::focusWindow());
	if (!windows.contains(current)) current = app->getLastActiveWindow();
	auto index = windows.indexOf(current);
	if (index < 0) index = 0;
	auto target = windows.at((index + step + windows.size()) % windows.size());
	Utils::smartShowWindow(target);
	auto focused = target->activeFocusItem();
	if ((!focused || focused == target->contentItem()) && !target->contentItem()->scopedFocusItem()) {
		auto first = target->contentItem()->nextItemInFocusChain(true);
		if (first) first->forceActiveFocus(Qt::TabFocusReason);
	}
}
