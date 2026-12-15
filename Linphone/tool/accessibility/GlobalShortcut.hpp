#ifndef GLOBAL_SHORTCUT_H_
#define GLOBAL_SHORTCUT_H_

#include <QAbstractNativeEventFilter>
#include <QObject>

class QSocketNotifier;

class GlobalShortcut : public QObject, public QAbstractNativeEventFilter {
	Q_OBJECT

public:
	GlobalShortcut(Qt::Key key, Qt::KeyboardModifiers modifiers, QObject *parent = nullptr);
	~GlobalShortcut();

	static const QString AlreadyUsedError;
	static const QString WaylandError;

	QString setRegistered(bool registered);
	bool nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result) override;

signals:
	void activated();

private:
	QString registerNative();
	void unregisterNative();

	Qt::Key mKey;
	Qt::KeyboardModifiers mModifiers;
	quint32 mId;
	bool mRegistered = false;
	void *mHandle = nullptr;
	QSocketNotifier *mNotifier = nullptr;
	unsigned int mNativeKey = 0;
	unsigned int mNativeModifiers = 0;
};

#endif
