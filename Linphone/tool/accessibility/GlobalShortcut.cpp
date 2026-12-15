#include "GlobalShortcut.hpp"
#include "tool/Utils.hpp"

#include <QKeySequence>

static quint32 gNextGlobalShortcutId = 1;

const QString GlobalShortcut::AlreadyUsedError =
    QStringLiteral("the key combination is already used by another application");
const QString GlobalShortcut::WaylandError = QStringLiteral("not supported in a Wayland session");

GlobalShortcut::GlobalShortcut(Qt::Key key, Qt::KeyboardModifiers modifiers, QObject *parent)
    : QObject(parent), mKey(key), mModifiers(modifiers), mId(gNextGlobalShortcutId++) {
}

GlobalShortcut::~GlobalShortcut() {
	setRegistered(false);
}

QString GlobalShortcut::setRegistered(bool registered) {
	if (registered == mRegistered) return QString();
	if (!registered) {
		unregisterNative();
		mRegistered = false;
		return QString();
	}
	auto error = registerNative();
	if (error.isEmpty()) mRegistered = true;
	else
		lWarning() << "[GlobalShortcut]" << QKeySequence(mModifiers | mKey).toString()
		           << "could not be registered system-wide:" << error;
	return error;
}

#ifndef Q_OS_WIN
bool GlobalShortcut::nativeEventFilter(const QByteArray &, void *, qintptr *) {
	return false;
}
#endif
