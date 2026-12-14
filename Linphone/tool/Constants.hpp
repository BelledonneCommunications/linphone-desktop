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

#ifndef CONSTANTS_H_
#define CONSTANTS_H_

#include <QDir>
#include <QObject>
#include <QRegularExpression>
#include <QString>

#include "config.h"

// =============================================================================

class Constants : public QObject {
	Q_OBJECT
public:
	Constants(QObject *parent = nullptr) : QObject(parent) {
	}

	//----------------------------------------------------------------------------------

	static constexpr char DefaultLocale[] = "en_EN";
	static constexpr char DefaultFont[] = "Noto Sans";
	static constexpr int DefaultFontPointSize = 10;

#ifdef __APPLE__
	static constexpr char DefaultEmojiFont[] = "Apple Color Emoji";
#else
	static constexpr char DefaultEmojiFont[] = "Noto Color Emoji";

#endif
	static constexpr int DefaultEmojiFontPointSize = 10;
	static QStringList getReactionsList();

	static constexpr size_t MaxLogsCollectionSize = 10485760 * 5; // 50MB.

	static constexpr int VersionUpdateCheckInterval = 86400000; // 24 hours in milliseconds.

	static constexpr char DefaultXmlrpcUri[] = "https://subscribe.linphone.org:444/wizard.php";
	static constexpr char DefaultUploadLogsServer[] =
	    "https://files.linphone.org:443/http-file-transfer-server/hft.php";
	static constexpr char RetiredUploadLogsServer[] = "https://www.linphone.org:444/lft.php";
	static constexpr char DefaultContactMessageExpireValue[] = "2419200";
	static constexpr char DefaultContactParametersOnRemove[] = "message-expires=0";
	static constexpr int DefaultExpires = 600;
	static constexpr int DefaultPublishExpires = 120;
	static constexpr char DownloadUrl[] = "https://www.linphone.org/technical-corner/linphone";
	static constexpr char VersionCheckReleaseUrl[] = "https://download.linphone.org/releases";
	static constexpr char VersionCheckNightlyUrl[] = "https://download.linphone.org/snapshots";
	static constexpr char PasswordRecoveryUrl[] = "https://subscribe.linphone.org/recovery/email";
	static constexpr char CguUrl[] = "https://www.linphone.org/en/terms-of-use/";
	static constexpr char PrivatePolicyUrl[] = "https://www.linphone.org/en/privacy-policy/";
	static constexpr char ContactUrl[] = "https://www.linphone.org/contact";
	static constexpr char TranslationUrl[] = "https://weblate.linphone.org/projects/linphone-desktop/";

	static constexpr int MaxMosaicParticipants =
	    6; // From 7, the mosaic quality will be limited to avoid useless computations

	static constexpr char LinphoneBZip2_exe[] = "https://download.linphone.org/releases/windows/tools/bzip2/bzip2.exe";
	static constexpr char LinphoneBZip2_dll[] = "https://download.linphone.org/releases/windows/tools/bzip2/bzip2.dll";
	static constexpr char DefaultRlsUri[] = "sips:rls@sip.linphone.org";
	static constexpr char DefaultLogsEmail[] = "linphone-desktop@belledonne-communications.com";

	static constexpr char DefaultFlexiAPIURL[] = "https://subscribe.linphone.org/api/"; // Need "/" at the end
	static constexpr char RemoteProvisioningURL[] = "https://subscribe.linphone.org/api/provisioning";
	static constexpr char RemoteProvisioningBasicAuth[] = "";
	// OAuth2 settings
	static constexpr char OAuth2AuthorizationUrl[] = "";
	static constexpr char OAuth2AccessTokenUrl[] = "";
	static constexpr char OAuth2RedirectUri[] = "";
	static constexpr char OAuth2Identifier[] = "";
	static constexpr char OAuth2Password[] = "";
	static constexpr char OAuth2Scope[] = "";
	static constexpr char DefaultOAuth2RemoteProvisioningHeader[] = "x-linphone-oauth2-token";

	Q_PROPERTY(QString PasswordRecoveryUrl MEMBER PasswordRecoveryUrl CONSTANT)
	Q_PROPERTY(QString CguUrl MEMBER CguUrl CONSTANT)
	Q_PROPERTY(QString PrivatePolicyUrl MEMBER PrivatePolicyUrl CONSTANT)
	Q_PROPERTY(QString ContactUrl MEMBER ContactUrl CONSTANT)
	Q_PROPERTY(QString TranslationUrl MEMBER TranslationUrl CONSTANT)
	Q_PROPERTY(QString DefaultFont MEMBER DefaultFont CONSTANT)
	Q_PROPERTY(QString DefaultLocale MEMBER DefaultLocale CONSTANT)
	Q_PROPERTY(int maxMosaicParticipants MEMBER MaxMosaicParticipants CONSTANT)
	Q_PROPERTY(QStringList reactionsList READ getReactionsList CONSTANT)
	Q_PROPERTY(QRegularExpression uriRegExp MEMBER mUriRegExp CONSTANT)

	// Uri regexp
	QRegularExpression mUriRegExp = QRegularExpression(
	    "(sip|sips):[[:alnum:]]+[.]*[[[:alnum:]]+[.]*[[:alnum:]]+]*:?[0-9]*?;transport=(tls|tcp|udp|dtls)");

	// For Webviews
	static constexpr char DefaultAssistantRegistrationUrl[] = "https://subscribe.linphone.org/register";
	static constexpr char DefaultAssistantLoginUrl[] = "https://subscribe.linphone.org/login";
	static constexpr char DefaultAssistantLogoutUrl[] = "https://subscribe.linphone.org/logout";
	static constexpr char DefaultRouteAddress[] = "sip:sip.linphone.org;transport=tls";

	//--------------

	// Max image size in bytes. (1Mb)
	static constexpr qint64 MaxImageSize = 1024000;    // In Bytes.
	static constexpr qint64 FileSizeLimit = 524288000; // In Bytes.
	static constexpr int ThumbnailImageFileWidth = 285;
	static constexpr int ThumbnailImageFileHeight = 345;

	//--------------------------------------------------------------------------------
	//								LINPHONE
	//--------------------------------------------------------------------------------

	static constexpr char LinphoneDomain[] = "sip.linphone.org"; // Use for checking if config are a Linphone
	static constexpr char WindowIconPath[] = ":/data/image/logo.svg";
	static constexpr char AppIconsPath[] = ":/data/image/";
	static constexpr char ApplicationMinimalQtVersion[] = "6.10.0";
	static constexpr char DefaultConferenceURI[] =
	    "sip:conference-factory@sip.linphone.org"; // Default for a Linphone account
	static constexpr char DefaultVideoConferenceURI[] =
	    "sip:videoconference-factory@sip.linphone.org"; // Default for a Linphone account
	static constexpr char DefaultLimeServerURL[] =
	    "https://lime.linphone.org/lime-server/lime-server.php"; // Default for a Linphone account

	static constexpr char PathAssistantConfig[] = "/" EXECUTABLE_NAME "/assistant/";
	static constexpr char PathAvatars[] = "/avatars/";
	static constexpr char PathFiles[] = "/files/";
	static constexpr char PathCaptures[] = "/" EXECUTABLE_NAME "/captures/";
	static constexpr char PathCodecs[] = "/codecs/";
	static constexpr char PathTools[] = "/tools/";
	static constexpr char PathLogs[] = "/logs/";
	static constexpr char PathVCards[] = "/vcards/";
	static constexpr char PathMetrics[] = "/metrics/";
#ifdef APPLE
	static constexpr char PathPlugins[] = "/Plugins/";
#else
	static constexpr char PathPlugins[] = "/plugins/";
#endif
	static constexpr char PathPluginsApp[] = "app/";
	static constexpr char PathBin[] = "/bin/";
	static constexpr char PathSounds[] = "/sounds/linphone";
	static constexpr char PathUserCertificates[] = "/usr-crt/";
#ifdef HAVE_CRASH_HANDLER
	static constexpr char PathCrashpad[] = "/crashpad/";
	static constexpr char PathCrashpadAttachments[] = "/crashpad/attachments/";
	static constexpr char PathCrashpadHandler[] = CRASHPAD_EXECUTABLE_NAME;
	static constexpr char BugsplatUrl[] = "https://" BUGSPLAT_DATABASE ".bugsplat.com/post/bp/crash/crashpad.php";
#endif

	static constexpr char PathCallHistoryList[] = "/call-history.db";
	static constexpr char PathConfig[] = "/linphonerc";
	static constexpr char PathDatabase[] = "/linphone.db";
	static constexpr char PathFactoryConfig[] = "/" EXECUTABLE_NAME "/linphonerc-factory";
	static constexpr char PathFriendsList[] = "/friends.db";
	static constexpr char PathRootCa[] = "/" EXECUTABLE_NAME "/rootca.pem";
	static constexpr char PathLimeDatabase[] = "/x3dh.c25519.sqlite3";
	static constexpr char PathMessageHistoryList[] = "/message-history.db";
	static constexpr char PathZrtpSecrets[] = "/zidcache";

	static constexpr char LanguagePath[] = ":/data/languages/";

	// The main windows of Linphone desktop.
	static constexpr char QmlViewMainWindow[] = "qrc:/qt/qml/Linphone/view/Page/Window/Main/MainWindow.qml";
	static constexpr char QmlViewCallsWindow[] = "qrc:/qt/qml/Linphone/view/Page/Window/Call/CallsWindow.qml";

	static constexpr char MainQmlUri[] = "Linphone";

	static constexpr char AttachVirtualWindowMethodName[] = "attachVirtualWindow";
	static constexpr char AboutPath[] = "qrc:/ui/views/App/Main/Dialogs/About.qml";

	static constexpr char AssistantViewName[] = "Assistant";

	static constexpr char AppDomain[] = "app";
	static constexpr char SrcPattern[] = "/Linphone/";
	static constexpr char LinphoneLocaleEncoding[] = "UTF-8"; // Alternative is to use "locale"
	static constexpr char VcardScheme[] = EXECUTABLE_NAME "-desktop:/";
	static constexpr int CbsCallInterval = 20;
	static constexpr char RcVersionName[] = "rc_version";
	static constexpr int RcVersionCurrent = 9; // 2 = Conference URI
	                                           // 3 = CPIM on basic chat rooms
	                                           // 4 = RTP bundle mode
	                                           // 5 = Video Conference URI
	                                           // 6 = 5.2.6 Publish expires
	                                           // 7 = 6.0.0 Lime algo + Video Policy + Routes + Log upload URL
	                                           // 8 = 5.3.x Video Policy (accept direction send/recv)
	                                           // 9 = 6.2.x Video Policy (accept direction recv only)
	static constexpr char DownloadDefaultFileName[] = "download";

//--------------------------------------------------------------------------------
//								CISCO
//--------------------------------------------------------------------------------
#if defined(Q_OS_LINUX) || defined(Q_OS_WIN)
	static constexpr char H264Description[] = "Provided by CISCO SYSTEM,INC";
#endif // if defined(Q_OS_LINUX) || defined(Q_OS_WIN)

#ifdef Q_OS_LINUX
	static constexpr char LibraryExtension[] = "so";
	static constexpr char H264InstallName[] = "libopenh264.so";
#ifdef Q_PROCESSOR_X86_64
	static constexpr char PluginUrlH264[] = "http://ciscobinary.openh264.org/libopenh264-2.2.0-linux64.6.so.bz2";
	static constexpr char PluginH264Check[] = "45ba1aaeb6213c19cd9622b79788e16b05beabc4d16a3a74e57f046a0826fd77";
#else
	static constexpr char PluginUrlH264[] = "http://ciscobinary.openh264.org/libopenh264-2.2.0-linux32.6.so.bz2";
	static constexpr char PluginH264Check[] = "bf18e0e79c4a23018b0ea5ad6d7dd14fd1b6a6189d2f88fd56dece019fc415c8";
#endif // ifdef Q_PROCESSOR_X86_64
#elif defined(Q_OS_WIN)
	static constexpr char LibraryExtension[] = "dll";
	static constexpr char H264InstallName[] = "openh264.dll";
#ifdef Q_OS_WIN64
	static constexpr char PluginUrlH264[] = "http://ciscobinary.openh264.org/openh264-2.2.0-win64.dll.bz2";
	static constexpr char PluginH264Check[] = "799e08c418b6cdeadfbe18d027392158face4a5c901d41f83712a20f0d41ad7d";
#else
	static constexpr char PluginUrlH264[] = "http://ciscobinary.openh264.org/openh264-2.2.0-win32.dll.bz2";
	static constexpr char PluginH264Check[] = "2205097a3a309271e15879b25a905eb290cfdd7fd7a8a0c1037e0458e5dc1f21";
#endif // ifdef Q_OS_WIN64
#endif // ifdef Q_OS_LINUX

	static constexpr char TEST_SERVER_HOST[] = "apps-tests1.linphone.org";
	static constexpr char TEST_SERVER_IPv4[] = "54.36.13.218";
	static constexpr char TEST_SERVER_IPv6[] = "2001:41d0:203:4b57::c/64";

	//--------------------------------------------------------------------------------
};

#endif
