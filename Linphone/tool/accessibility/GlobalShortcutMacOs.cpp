#include "GlobalShortcut.hpp"

#include <QHash>
#include <QPointer>

#include <Carbon/Carbon.h>

static QHash<UInt32, QPointer<GlobalShortcut>> gGlobalShortcuts;
static EventHandlerRef gGlobalShortcutHandler = nullptr;

static OSStatus onGlobalShortcutPressed(EventHandlerCallRef, EventRef event, void *) {
	EventHotKeyID hotKeyId;
	if (GetEventParameter(event, kEventParamDirectObject, typeEventHotKeyID, nullptr, sizeof(hotKeyId), nullptr,
	                      &hotKeyId) != noErr)
		return eventNotHandledErr;
	auto shortcut = gGlobalShortcuts.value(hotKeyId.id);
	if (!shortcut) return eventNotHandledErr;
	emit shortcut->activated();
	return noErr;
}

static int findKeyCode(UniChar character) {
	TISInputSourceRef source = TISCopyCurrentASCIICapableKeyboardLayoutInputSource();
	if (!source) return -1;
	int keyCode = -1;
	auto layoutData = static_cast<CFDataRef>(TISGetInputSourceProperty(source, kTISPropertyUnicodeKeyLayoutData));
	if (layoutData) {
		auto layout = reinterpret_cast<const UCKeyboardLayout *>(CFDataGetBytePtr(layoutData));
		for (UInt16 code = 0; code < 128 && keyCode < 0; ++code) {
			UInt32 deadKeyState = 0;
			UniChar characters[4];
			UniCharCount length = 0;
			if (UCKeyTranslate(layout, code, kUCKeyActionDown, 0, LMGetKbdType(), kUCKeyTranslateNoDeadKeysBit,
			                   &deadKeyState, 4, &length, characters) == noErr &&
			    length == 1 && characters[0] == character)
				keyCode = code;
		}
	}
	CFRelease(source);
	return keyCode;
}

QString GlobalShortcut::registerNative() {
	if (mKey < Qt::Key_A || mKey > Qt::Key_Z) return QStringLiteral("unsupported key");
	int keyCode = findKeyCode(UniChar('a' + (mKey - Qt::Key_A)));
	if (keyCode < 0) return QStringLiteral("the key is not in the keyboard layout");
	if (!gGlobalShortcutHandler) {
		EventTypeSpec eventType = {kEventClassKeyboard, kEventHotKeyPressed};
		OSStatus status =
		    InstallApplicationEventHandler(&onGlobalShortcutPressed, 1, &eventType, nullptr, &gGlobalShortcutHandler);
		if (status != noErr) {
			gGlobalShortcutHandler = nullptr;
			return QStringLiteral("InstallApplicationEventHandler failed with status %1").arg(status);
		}
	}
	UInt32 modifiers = 0;
	if (mModifiers & Qt::ControlModifier) modifiers |= cmdKey;
	if (mModifiers & Qt::MetaModifier) modifiers |= controlKey;
	if (mModifiers & Qt::ShiftModifier) modifiers |= shiftKey;
	if (mModifiers & Qt::AltModifier) modifiers |= optionKey;
	EventHotKeyID hotKeyId = {0, mId};
	EventHotKeyRef hotKey = nullptr;
	OSStatus status = RegisterEventHotKey(UInt32(keyCode), modifiers, hotKeyId, GetApplicationEventTarget(),
	                                      kEventHotKeyExclusive, &hotKey);
	if (status == eventHotKeyExistsErr) return AlreadyUsedError;
	if (status != noErr) return QStringLiteral("RegisterEventHotKey failed with status %1").arg(status);
	mHandle = hotKey;
	gGlobalShortcuts.insert(mId, this);
	return QString();
}

void GlobalShortcut::unregisterNative() {
	gGlobalShortcuts.remove(mId);
	UnregisterEventHotKey(static_cast<EventHotKeyRef>(mHandle));
	mHandle = nullptr;
}
