import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic as Control
import Linphone
import SettingsCpp 1.0
import UtilsCpp
import 'qrc:/qt/qml/Linphone/view/Style/buttonStyle.js' as ButtonStyle
import "qrc:/qt/qml/Linphone/view/Control/Tool/Helper/utils.js" as Utils

// Action URLs: HTTP GET requests sent on events (like Snom phones).
// Values are written immediately into the [action_url] config section.
AbstractSettingsLayout {
	id: mainItem
	width: parent?.width
	saveButtonVisible: false

	contentModel: [
		{
			title: "",
			subTitle: "",
			contentComponent: generalComponent
		},
		{
			//: "URLs"
			title: qsTr("settings_action_url_events_title"),
			//: "Une requête HTTP GET est envoyée à l'URL lors de l'événement. Laisser vide pour désactiver."
			subTitle: qsTr("settings_action_url_events_subtitle"),
			contentComponent: urlsComponent
		},
		{
			//: "Paramètres"
			title: qsTr("settings_action_url_placeholders_title"),
			//: "Les paramètres suivants sont remplacés dans l'URL (encodés)."
			subTitle: qsTr("settings_action_url_placeholders_subtitle"),
			contentComponent: placeholdersComponent
		}
	]

	property var events: [
		//: "Appel entrant"
		{key: "incoming_call", title: qsTr("settings_action_url_incoming_call")},
		//: "Appel sortant"
		{key: "outgoing_call", title: qsTr("settings_action_url_outgoing_call")},
		//: "Appel connecté"
		{key: "call_connected", title: qsTr("settings_action_url_call_connected")},
		//: "Appel terminé"
		{key: "call_ended", title: qsTr("settings_action_url_call_ended")},
		//: "Appel manqué"
		{key: "missed_call", title: qsTr("settings_action_url_missed_call")},
		//: "Appel en pause"
		{key: "call_hold", title: qsTr("settings_action_url_call_hold")},
		//: "Reprise de l'appel"
		{key: "call_resume", title: qsTr("settings_action_url_call_resume")},
		//: "Ne pas déranger activé"
		{key: "dnd_on", title: qsTr("settings_action_url_dnd_on")},
		//: "Ne pas déranger désactivé"
		{key: "dnd_off", title: qsTr("settings_action_url_dnd_off")},
		//: "Transfert d'appel activé"
		{key: "forward_on", title: qsTr("settings_action_url_forward_on")},
		//: "Transfert d'appel désactivé"
		{key: "forward_off", title: qsTr("settings_action_url_forward_off")},
		//: "Enregistrement réussi"
		{key: "registration_ok", title: qsTr("settings_action_url_registration_ok")},
		//: "Échec de l'enregistrement"
		{key: "registration_failed", title: qsTr("settings_action_url_registration_failed")},
		//: "Application prête"
		{key: "app_ready", title: qsTr("settings_action_url_app_ready")}
	]

	Component {
		id: generalComponent
		ColumnLayout {
			spacing: Utils.getSizeWithScreenRatio(20)
			SwitchSetting {
				Layout.fillWidth: true
				//: "Activer les URL d'action"
				titleText: qsTr("settings_action_url_enable_title")
				//: "Envoie une requête HTTP GET aux URL configurées lors des événements"
				subTitleText: qsTr("settings_action_url_enable_subtitle")
				propertyName: "actionUrlsEnabled"
				propertyOwner: SettingsCpp
			}
		}
	}

	Component {
		id: urlsComponent
		ColumnLayout {
			spacing: Utils.getSizeWithScreenRatio(16)
			Repeater {
				model: mainItem.events
				delegate: RowLayout {
					id: row
					required property var modelData
					Layout.fillWidth: true
					spacing: Utils.getSizeWithScreenRatio(10)
					// Proxy object so that DecoratedTextField can write a single map entry.
					// The field must only be created once the stored value is known: it writes its
					// content back to the proxy and would otherwise erase the URL.
					QtObject {
						id: urlProxy
						property string value
						Component.onCompleted: {
							value = SettingsCpp.actionUrls[row.modelData.key] || ""
							valueChanged.connect(function() {
								SettingsCpp.setActionUrl(row.modelData.key, urlProxy.value)
							})
							fieldLoader.active = true
						}
					}
					// DecoratedTextField takes the width of its parent.
					ColumnLayout {
						Layout.fillWidth: true
						Loader {
							id: fieldLoader
							Layout.fillWidth: true
							active: false
							sourceComponent: DecoratedTextField {
								title: row.modelData.title
								placeHolder: "http://"
								useTitleAsPlaceHolder: false
								propertyName: "value"
								propertyOwner: urlProxy
								toValidate: true
								isValid: function(text) {
									return text.length === 0 || /^https?:\/\/\S+$/i.test(text)
								}
							}
						}
					}
					MediumButton {
						Layout.alignment: Qt.AlignBottom
						//: "Tester"
						text: qsTr("settings_action_url_test")
						style: ButtonStyle.tertiary
						enabled: urlProxy.value.length > 0
						Accessible.name: text + " " + row.modelData.title
						onClicked: SettingsCpp.testActionUrl(row.modelData.key)
					}
				}
			}
		}
	}

	Component {
		id: placeholdersComponent
		ColumnLayout {
			spacing: Utils.getSizeWithScreenRatio(6)
			Repeater {
				model: [
					//: "Nom de l'événement"
					{name: "$event", text: qsTr("settings_action_url_param_event")},
					//: "Numéro / nom d'utilisateur du correspondant"
					{name: "$remote", text: qsTr("settings_action_url_param_remote")},
					//: "Adresse SIP du correspondant"
					{name: "$remote_uri", text: qsTr("settings_action_url_param_remote_uri")},
					//: "Nom affiché du correspondant"
					{name: "$display_name", text: qsTr("settings_action_url_param_display_name")},
					//: "Numéro / nom d'utilisateur local"
					{name: "$local", text: qsTr("settings_action_url_param_local")},
					//: "Adresse SIP locale"
					{name: "$local_uri", text: qsTr("settings_action_url_param_local_uri")},
					//: "Compte concerné"
					{name: "$account", text: qsTr("settings_action_url_param_account")},
					//: "Identifiant de l'appel (Call-ID)"
					{name: "$call_id", text: qsTr("settings_action_url_param_call_id")},
					//: "Direction : in / out"
					{name: "$direction", text: qsTr("settings_action_url_param_direction")},
					//: "Début de l'appel (ISO 8601)"
					{name: "$start", text: qsTr("settings_action_url_param_start")},
					//: "Début de l'appel (horodatage Unix)"
					{name: "$start_ts", text: qsTr("settings_action_url_param_start_ts")},
					//: "Fin de l'appel (ISO 8601)"
					{name: "$end", text: qsTr("settings_action_url_param_end")},
					//: "Durée en secondes"
					{name: "$duration", text: qsTr("settings_action_url_param_duration")},
					//: "Statut : success, missed, declined, aborted…"
					{name: "$status", text: qsTr("settings_action_url_param_status")},
					//: "Raison / message"
					{name: "$reason", text: qsTr("settings_action_url_param_reason")},
					//: "Destination du transfert"
					{name: "$forward_target", text: qsTr("settings_action_url_param_forward_target")},
					//: "Date de l'événement (ISO 8601)"
					{name: "$timestamp", text: qsTr("settings_action_url_param_timestamp")}
				]
				delegate: RowLayout {
					required property var modelData
					Layout.fillWidth: true
					spacing: Utils.getSizeWithScreenRatio(10)
					Text {
						Layout.preferredWidth: Utils.getSizeWithScreenRatio(130)
						text: modelData.name
						font: Typography.p2l
					}
					Text {
						Layout.fillWidth: true
						text: modelData.text
						font: Typography.p1
						wrapMode: Text.WordWrap
					}
				}
			}
			Text {
				Layout.fillWidth: true
				Layout.topMargin: Utils.getSizeWithScreenRatio(10)
				//: "Exemple : http://serveur/hook?evt=$event&nr=$remote&debut=$start&duree=$duration"
				text: qsTr("settings_action_url_example")
				font: Typography.p1
				wrapMode: Text.WrapAnywhere
			}
		}
	}
}
