#include "GlobalShortcut.hpp"

#include <QCoreApplication>
#include <windows.h>

QString GlobalShortcut::registerNative() {
	if (mKey < Qt::Key_A || mKey > Qt::Key_Z) return QStringLiteral("unsupported key");
	UINT modifiers = MOD_NOREPEAT;
	if (mModifiers & Qt::ControlModifier) modifiers |= MOD_CONTROL;
	if (mModifiers & Qt::ShiftModifier) modifiers |= MOD_SHIFT;
	if (mModifiers & Qt::AltModifier) modifiers |= MOD_ALT;
	if (mModifiers & Qt::MetaModifier) modifiers |= MOD_WIN;
	if (!RegisterHotKey(nullptr, int(mId), modifiers, UINT(mKey))) {
		auto error = GetLastError();
		if (error == ERROR_HOTKEY_ALREADY_REGISTERED) return AlreadyUsedError;
		return QStringLiteral("RegisterHotKey failed with error %1").arg(error);
	}
	QCoreApplication::instance()->installNativeEventFilter(this);
	return QString();
}

void GlobalShortcut::unregisterNative() {
	if (auto application = QCoreApplication::instance()) application->removeNativeEventFilter(this);
	UnregisterHotKey(nullptr, int(mId));
}

bool GlobalShortcut::nativeEventFilter(const QByteArray &, void *message, qintptr *) {
	auto msg = static_cast<MSG *>(message);
	if (msg->message != WM_HOTKEY || msg->wParam != WPARAM(mId)) return false;
	emit activated();
	return true;
}
