#include "GlobalShortcut.hpp"

#include <QGuiApplication>
#include <QSocketNotifier>

#include <X11/Xlib.h>
#include <X11/keysym.h>

static bool gGlobalShortcutGrabFailed = false;
static const unsigned int gGlobalShortcutLockMasks[] = {0, LockMask, Mod2Mask, LockMask | Mod2Mask};
static const unsigned int gGlobalShortcutModifierMask = ControlMask | ShiftMask | Mod1Mask | Mod4Mask;

static int onGlobalShortcutGrabError(Display *, XErrorEvent *event) {
	if (event->error_code == BadAccess) gGlobalShortcutGrabFailed = true;
	return 0;
}

QString GlobalShortcut::registerNative() {
	if (mKey < Qt::Key_A || mKey > Qt::Key_Z) return QStringLiteral("unsupported key");
	if (QGuiApplication::platformName() == QStringLiteral("wayland") || qEnvironmentVariableIsSet("WAYLAND_DISPLAY"))
		return WaylandError;
	if (QGuiApplication::platformName() != QStringLiteral("xcb"))
		return QStringLiteral("not supported on the %1 platform").arg(QGuiApplication::platformName());
	Display *display = XOpenDisplay(nullptr);
	if (!display) return QStringLiteral("cannot open the X display");
	KeyCode keyCode = XKeysymToKeycode(display, XK_a + (mKey - Qt::Key_A));
	if (keyCode == 0) {
		XCloseDisplay(display);
		return QStringLiteral("the key is not in the keyboard layout");
	}
	unsigned int modifiers = 0;
	if (mModifiers & Qt::ControlModifier) modifiers |= ControlMask;
	if (mModifiers & Qt::ShiftModifier) modifiers |= ShiftMask;
	if (mModifiers & Qt::AltModifier) modifiers |= Mod1Mask;
	if (mModifiers & Qt::MetaModifier) modifiers |= Mod4Mask;
	Window root = DefaultRootWindow(display);
	XSync(display, False);
	gGlobalShortcutGrabFailed = false;
	auto previousHandler = XSetErrorHandler(onGlobalShortcutGrabError);
	for (auto lockMask : gGlobalShortcutLockMasks)
		XGrabKey(display, keyCode, modifiers | lockMask, root, False, GrabModeAsync, GrabModeAsync);
	XSync(display, False);
	XSetErrorHandler(previousHandler);
	if (gGlobalShortcutGrabFailed) {
		XCloseDisplay(display);
		return AlreadyUsedError;
	}
	mHandle = display;
	mNativeKey = keyCode;
	mNativeModifiers = modifiers;
	mNotifier = new QSocketNotifier(ConnectionNumber(display), QSocketNotifier::Read, this);
	connect(mNotifier, &QSocketNotifier::activated, this, [this, display] {
		bool pressed = false;
		while (XPending(display)) {
			XEvent event;
			XNextEvent(display, &event);
			if (event.type == KeyPress && event.xkey.keycode == mNativeKey &&
			    (event.xkey.state & gGlobalShortcutModifierMask) == mNativeModifiers)
				pressed = true;
		}
		if (pressed) emit activated();
	});
	return QString();
}

void GlobalShortcut::unregisterNative() {
	mNotifier->setEnabled(false);
	mNotifier->deleteLater();
	mNotifier = nullptr;
	XCloseDisplay(static_cast<Display *>(mHandle));
	mHandle = nullptr;
}
