import QtCore
import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic as Control
import QtQuick.Dialogs

import Linphone
import UtilsCpp
import SettingsCpp
import 'qrc:/qt/qml/Linphone/view/Style/buttonStyle.js' as ButtonStyle
import "qrc:/qt/qml/Linphone/view/Control/Tool/Helper/utils.js" as Utils

Dialog {
	id: mainItem
	
	property string identity
	property string domain
	readonly property string password: passwordEdit.text
	property var callback// Define cb(var) function

    //: Authentification requise
    property var overriddenTitle: qsTr("account_settings_dialog_invalid_password_title")
    //: La connexion a échoué pour le compte %1. Vous pouvez renseigner votre mot de passe à nouveau ou bien vérifier les options de configuration de votre compte.
    property var overriddenDescription: qsTr("account_settings_dialog_invalid_password_message").arg(mainItem.identity)

    topPadding: Utils.getSizeWithScreenRatio(20)
    bottomPadding: Utils.getSizeWithScreenRatio(20)
    leftPadding: Utils.getSizeWithScreenRatio(20)
    rightPadding: Utils.getSizeWithScreenRatio(20)
    width: Utils.getSizeWithScreenRatio(637)
	modal: true
	closePolicy: Popup.NoAutoClose
	
	onAccepted: {
		if( callback) callback.cb(password)
		close()
	}
	onRejected: close()
	Component.onDestruction: if(callback) callback.destroy()
	
	content: ColumnLayout {
        spacing: Utils.getSizeWithScreenRatio(20)
		id: contentLayout
        Text {
            text: mainItem.overriddenTitle
            Layout.fillWidth: true
            Layout.preferredWidth: Utils.getSizeWithScreenRatio(250)
            Layout.alignment: Qt.AlignHCenter
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            font {
                pixelSize: Typography.h3.pixelSize
                weight: Typography.h3.weight
            }
        }
		Text {
			Layout.fillWidth: true
            Layout.preferredWidth: Utils.getSizeWithScreenRatio(250)
			Layout.alignment: Qt.AlignHCenter
			horizontalAlignment: Text.AlignHCenter
			wrapMode: Text.Wrap
            text: mainItem.overriddenDescription
            font.pixelSize: Utils.getSizeWithScreenRatio(16)
            font {
                pixelSize: Typography.h4.pixelSize
                weight: Typography.h4.weight
            }
		}
        FormItemLayout {
            id: passwordItem
            Layout.fillWidth: true
            label: qsTr("password")
            enableErrorText: true
            mandatory: true
            contentItem: TextField {
                id: passwordEdit
                hidden: true
                width: parent.width
                isError: passwordItem.errorTextVisible
                KeyNavigation.down: cancelButton
                //: %1 mandatory
			    accessibleName: qsTr("mandatory_field_accessible_name").arg(qsTr("password"))
            }
        }
	}

	buttons: [
		MediumButton {
			id: cancelButton
            Layout.topMargin: Utils.getSizeWithScreenRatio(10)
            //: "Annuler
            text: qsTr("cancel")
			style: ButtonStyle.secondary
			onClicked: mainItem.rejected()
			KeyNavigation.up: passwordEdit
			KeyNavigation.right: connectButton
		},
		MediumButton {
			id: connectButton
            Layout.topMargin: Utils.getSizeWithScreenRatio(10)
            //: Connexion
            text: qsTr("assistant_account_login")
			style: ButtonStyle.main
			KeyNavigation.up: passwordEdit
			KeyNavigation.right: cancelButton
			onClicked: {
				passwordItem.errorMessage = ""
                if (passwordEdit.text.length == 0) {
                    //: Veuillez saisir un mot de passe
                    passwordItem.errorMessage = qsTr("assistant_account_login_missing_password")
					return
				}
				mainItem.accepted()
			}
		}
	]
}
