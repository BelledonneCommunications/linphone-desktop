import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic as Control
import QtQuick.Effects
import Linphone
import SettingsCpp
import CustomControls 1.0
import 'qrc:/qt/qml/Linphone/view/Control/Tool/Helper/utils.js' as Utils

Control.TabBar {
	id: mainItem
	objectName: "verticalTabBar"
    //spacing: Utils.getSizeWithScreenRatio(32)
    topPadding: Utils.getSizeWithScreenRatio(36)

	property var model
	readonly property alias cornerRadius: bottomLeftCorner.radius

	property AccountGui defaultAccount

	property int visibleCount: 0

	
	// Call it after model is ready. If done before, Repeater will not be updated
	function initButtons(){
		actionsRepeater.model = mainItem.model
	}
	property int arrowActivationIndex: -1
	function focusTab(fromIndex, step) {
		for (var i = fromIndex + step; i >= 0 && i < mainItem.count; i += step) {
			var tab = mainItem.itemAt(i)
			if (tab && tab.visible) {
				var entry = mainItem.model ? mainItem.model[i] : undefined
				mainItem.arrowActivationIndex = entry && entry.link ? -1 : i
				tab.forceActiveFocus(step > 0 ? Qt.TabFocusReason : Qt.BacktabFocusReason)
				return
			}
		}
	}
	function activateArrowTarget(index) {
		if (index < 0 || index !== mainItem.arrowActivationIndex)
			return
		mainItem.arrowActivationIndex = -1
		var tab = mainItem.itemAt(index)
		if (tab && tab.visible && tab.activeFocus && index !== mainItem.currentIndex)
			mainItem.setCurrentIndex(index)
	}
	function updateVisibleCount() {
		mainItem.visibleCount = 0
		contentChildren.forEach(child => {
			if (child.visible) mainItem.visibleCount = mainItem.visibleCount + 1
		})
	}
	
	onDefaultAccountChanged: {
		if (defaultAccount) defaultAccount.core?.lRefreshNotifications()
	}

    Connections {
        target: SettingsCpp
        function onDisableMeetingsFeatureChanged() {
            initButtons()
        }
        function onDisableChatFeatureChanged() {
            initButtons()
        }
    }
	
    contentItem: ListView {
        model: mainItem.contentModel
        currentIndex: mainItem.currentIndex

        spacing: mainItem.spacing
        orientation: ListView.Vertical
        // boundsBehavior: Flickable.StopAtBounds
        flickableDirection: Flickable.AutoFlickIfNeeded
        // snapMode: ListView.SnapToItem

        // highlightMoveDuration: 0
        // highlightRangeMode: ListView.ApplyRange
        // preferredHighlightBegin: 40
        // preferredHighlightEnd: width - 40
    }

	background: Item {
		id: background
		anchors.fill: parent
		Rectangle {
			id: bottomLeftCorner
			anchors.fill: parent
			color: DefaultStyle.main1_500_main
            radius: Utils.getSizeWithScreenRatio(25)
		}
		Rectangle {
			color: DefaultStyle.main1_500_main
			anchors.left: parent.left
			anchors.top: parent.top
			width: parent.width/2
			height: parent.height/2
		}
		Rectangle {
			color: DefaultStyle.main1_500_main
			y: parent.y + parent.height/2
			width: parent.width
			height: parent.height/2
		}
	}
	
    Repeater {
		id: actionsRepeater
		Control.TabButton {
			id: tabButton
			objectName: "mainTab" + index
			width: mainItem.width
			Binding on height {
				when: !tabButton.visible
				value: 0
			}
    		anchors.topMargin: index === 0 ? Utils.getSizeWithScreenRatio(36) : 0
            bottomInset:  Utils.getSizeWithScreenRatio(32)
            topInset:  Utils.getSizeWithScreenRatio(32)
			hoverEnabled: true
			visible: modelData?.visible != undefined ? modelData.visible : true
			onVisibleChanged: mainItem.updateVisibleCount()
			text: modelData.label
			property bool keyboardFocus: FocusHelper.keyboardFocus
			focusPolicy: Qt.StrongFocus
			activeFocusOnTab: mainItem.currentIndex < 0 ? TabBar.index === 0 : TabBar.index === mainItem.currentIndex
			Accessible.name: tabBadge.visible ? text + ", " + tabBadge.Accessible.name : text
			Accessible.selectable: true
			Accessible.selected: TabBar.index === mainItem.currentIndex
			TabBar.onIndexChanged: if (TabBar.index >= 0 && TabBar.index === mainItem.currentIndex) checked = true
			Accessible.onCheckableChanged: if (Qt.platform.os === "windows" && Accessible.checkable) Accessible.checkable = false
			Accessible.onCheckedChanged: if (Qt.platform.os === "windows" && Accessible.checked) Accessible.checked = false
			Component.onCompleted: if (Qt.platform.os === "windows") {
				Accessible.checkable = false
				Accessible.checked = false
			}
			UnreadNotification {
				id: tabBadge
				focusPolicy: Qt.NoFocus
				activeFocusOnTab: false
				badgeType: modelData.label
				kind: index === 0 ? "missedCalls" : index === 2 ? "unreadMessages" : ""
				unread: !defaultAccount
				? -1
				: index === 0 
					? defaultAccount.core?.unreadCallNotifications || -1
					: index === 2 
						? defaultAccount.core?.unreadMessageNotifications || -1
						: 0
				anchors.right: parent.right
                anchors.rightMargin: Utils.getSizeWithScreenRatio(15)
				anchors.top: parent.top
			}
			MouseArea {
				anchors.fill: tabButton
				cursorShape: tabButton.hovered ? Qt.PointingHandCursor : Qt.ArrowCursor
				acceptedButtons: Qt.NoButton				
			}
			background: Rectangle {
				// Black border for keyboard navigation
				visible: tabButton.keyboardFocus
				color: "transparent"
				border.color: DefaultStyle.main2_900
				border.width: Utils.getSizeWithScreenRatio(3)
				radius: Utils.getSizeWithScreenRatio(5)
				anchors.fill: tabButton
			}
			contentItem: ColumnLayout {
				EffectImage {
					id: buttonIcon
					property real buttonSize: Utils.getSizeWithScreenRatio(mainItem.currentIndex !== index && tabButton.hovered ? 26 : 24)
					imageSource: mainItem.currentIndex === index ? modelData.selectedIcon : modelData.icon
					Layout.preferredWidth: buttonSize
					Layout.preferredHeight: buttonSize
					Layout.alignment: Qt.AlignHCenter
					fillMode: Image.PreserveAspectFit
					colorizationColor: DefaultStyle.grey_0
					useColor: !modelData.colored
					onStatusChanged: if (status === Image.Ready && !buttonText.visible) buttonText.visible = true
				}
				Text {
					id: buttonText
					text: modelData.label
					visible: false
					font {
						weight: mainItem.currentIndex === index
							? Utils.getSizeWithScreenRatio(800)
							: tabButton.hovered
								? Utils.getSizeWithScreenRatio(600)
								: Utils.getSizeWithScreenRatio(400)
						pixelSize: Utils.getSizeWithScreenRatio(11)
					}
					color: DefaultStyle.grey_0
					Layout.fillWidth: true
					Layout.preferredHeight: txtMeter.height
					Layout.alignment: Qt.AlignHCenter
					horizontalAlignment: Text.AlignHCenter
					leftPadding: Utils.getSizeWithScreenRatio(3)
					rightPadding: Utils.getSizeWithScreenRatio(3)
				}
			}
			TextMetrics {
				id: txtMeter
				text: modelData.label
				font: buttonText.font
				Component.onCompleted: {
                    font.weight = Utils.getSizeWithScreenRatio(800)
					mainItem.implicitWidth = Math.max(mainItem.implicitWidth, advanceWidth + buttonIcon.buttonSize)
				}
			}
			Keys.onPressed: event => {
				if (event.key === Qt.Key_Down || event.key === Qt.Key_Up || event.key === Qt.Key_Right || event.key === Qt.Key_Left) {
					event.accepted = true
					mainItem.focusTab(TabBar.index, event.key === Qt.Key_Down || event.key === Qt.Key_Right ? 1 : -1)
				} else if (event.key === Qt.Key_Tab || event.key === Qt.Key_Backtab) {
					mainItem.activateArrowTarget(TabBar.index)
					var forward = event.key === Qt.Key_Tab && !(event.modifiers & Qt.ShiftModifier)
					var stop = mainItem.itemAt(mainItem.currentIndex) || tabButton
					var next = stop.nextItemInFocusChain(forward)
					if (next && next !== tabButton) {
						event.accepted = true
						next.forceActiveFocus(forward ? Qt.TabFocusReason : Qt.BacktabFocusReason)
					}
				}
			}
			Keys.onReleased: event => {
				if ((event.key === Qt.Key_Down || event.key === Qt.Key_Up || event.key === Qt.Key_Right || event.key === Qt.Key_Left) && !event.isAutoRepeat) {
					event.accepted = true
					mainItem.activateArrowTarget(TabBar.index)
				}
			}
			onActiveFocusChanged: if (!activeFocus && mainItem.arrowActivationIndex === TabBar.index) mainItem.arrowActivationIndex = -1
			Accessible.onPressAction: tabButton.clicked()
			onClicked: {
				mainItem.setCurrentIndex(TabBar.index)
				if (tabButton.keyboardFocus)
					//: "Onglet %1 sélectionné"
					tabButton.Accessible.announce(qsTr("tab_selected_accessible_announcement").arg(modelData.label))
			}
		}
	}
}
