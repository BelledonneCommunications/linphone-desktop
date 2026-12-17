import QtQuick
import QtQuick.Layouts
import QtQml.Models
import QtQuick.Controls.Basic as Control
import Linphone
import "qrc:/qt/qml/Linphone/view/Control/Tool/Helper/utils.js" as Utils
import "qrc:/qt/qml/Linphone/view/Style/buttonStyle.js" as ButtonStyle

Control.Control {
	id: mainItem
	property var callCore: null
	property string conversationTitle: ""
	property bool startCallAvailable: false
	property bool changingEditor: false
	property bool synchronizingTimeline: false
	property int timelineRevision: 0
	property bool multilinePasteFlattened: false
	readonly property bool darkTheme: DefaultStyle.grey_0.hslLightness < 0.5
	readonly property bool callEnded: !!callCore && (callCore.state === LinphoneEnums.CallState.End
		|| callCore.state === LinphoneEnums.CallState.Released || callCore.state === LinphoneEnums.CallState.Error)
	readonly property bool canType: !!callCore && callCore.realtimeTextAvailable
		&& !callCore.realtimeTextCommitting
	readonly property string statusText: !callCore ? qsTr("Start a call with this contact to use real-time text.")
		: callEnded ? qsTr("Call ended. You can still read the text below.")
		: callCore.realtimeTextUpdating ? qsTr("Changing real-time text…")
		: callCore.realtimeTextCommitting ? qsTr("Starting a new line…")
		: callCore.realtimeTextAvailable ? qsTr("Each character appears immediately in its chat bubble.")
		: callCore.realtimeTextEnabled ? qsTr("Real-time text is paused with the call.")
		: qsTr("RTT is not active with this contact.")
	signal startCallRequested()

	padding: Utils.getSizeWithScreenRatio(16)
	Accessible.role: Accessible.Pane
	Accessible.name: qsTr("Real-time text conversation")

	function setEditorText(value) {
		if (!editor) return
		changingEditor = true
		editor.text = value
		editor.cursorPosition = editor.length
		changingEditor = false
	}

	function syncEditor() {
		setEditorText(callCore ? callCore.realtimeTextDraft : "")
		multilinePasteFlattened = false
	}

	function syncMessages(reset) {
		if (!timeline || !bubbleModel) return
		var source = callCore ? callCore.realtimeTextMessages : []
		var follow = reset || timeline.followTail || bubbleModel.count === 0
		var firstIndex = timeline.indexAt(0, timeline.contentY + 1)
		var firstId = firstIndex >= 0 ? bubbleModel.get(firstIndex).messageId : -1
		var firstItem = firstIndex >= 0 ? timeline.itemAtIndex(firstIndex) : null
		var offset = firstItem ? timeline.contentY - firstItem.y : 0
		synchronizingTimeline = true
		var revision = ++timelineRevision
		if (reset) { bubbleModel.clear(); timeline.followTail = true }
		// A character or Enter changes the same delegate instead of resetting every bubble.
		for (var i = 0; i < source.length; ++i) {
			var message = source[i]
			if (i >= bubbleModel.count || bubbleModel.get(i).messageId !== message.id) {
				var existing = -1
				for (var j = i + 1; j < bubbleModel.count; ++j) {
					if (bubbleModel.get(j).messageId === message.id) { existing = j; break }
				}
				if (existing >= 0) bubbleModel.remove(i, existing - i)
				else bubbleModel.insert(i, { messageId: message.id, outgoing: message.outgoing,
					body: message.text, committed: message.committed })
			}
			bubbleModel.setProperty(i, "body", message.text)
			bubbleModel.setProperty(i, "committed", message.committed)
			bubbleModel.setProperty(i, "outgoing", message.outgoing)
		}
		if (bubbleModel.count > source.length) bubbleModel.remove(source.length, bubbleModel.count - source.length)
		Qt.callLater(function() {
			if (revision !== mainItem.timelineRevision) return
			timeline.forceLayout()
			var shouldFollow = follow && timeline.followTail
			if (shouldFollow) timeline.positionViewAtEnd()
			else if (!follow && firstId >= 0 && !timeline.moving) {
				for (var index = 0; index < bubbleModel.count; ++index) {
					if (bubbleModel.get(index).messageId === firstId) {
						timeline.positionViewAtIndex(index, ListView.Beginning)
						timeline.contentY += offset
						break
					}
				}
			}
			timeline.followTail = shouldFollow
			mainItem.synchronizingTimeline = false
		})
	}

	onCallCoreChanged: { syncEditor(); syncMessages(true) }
	Component.onCompleted: { syncEditor(); syncMessages(true) }

	Connections {
		target: mainItem.callCore
		// Mirror the active editor without echoing its characters back to SIP.
        function onRealtimeTextDraftChanged() {
            if (editor && !editor.activeFocus) mainItem.syncEditor()
        }
        function onRealtimeTextMessagesChanged() { mainItem.syncMessages(false) }
		function onRealtimeTextLineCommitted() {
			mainItem.setEditorText("")
			mainItem.multilinePasteFlattened = false
			Qt.callLater(function() {
				if (editor.enabled) editor.forceActiveFocus()
			})
		}
		function onRealtimeTextErrorChanged() {
			// Clearing an old error while typing must not restore a stale queued draft.
			if (mainItem.callCore && mainItem.callCore.realtimeTextError.length > 0)
				mainItem.syncEditor()
		}
	}

	ListModel { id: bubbleModel }

	contentItem: ColumnLayout {
		spacing: Utils.getSizeWithScreenRatio(8)
        RowLayout {
            Layout.fillWidth: true
            ColumnLayout {
                Layout.fillWidth: true
                spacing: Utils.getSizeWithScreenRatio(3)
                Text {
                    Layout.fillWidth: true
                    text: mainItem.conversationTitle.length > 0
                        ? qsTr("Real-time text with %1").arg(mainItem.conversationTitle) : qsTr("Real-time text (RTT)")
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                    font.pixelSize: Utils.getSizeWithScreenRatio(14)
                    font.bold: true
                    Accessible.name: text
                }
                Text {
                    Layout.fillWidth: true
                    text: mainItem.statusText
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                    font.pixelSize: Utils.getSizeWithScreenRatio(13)
                    Accessible.name: text
                }
            }
            SmallButton {
                visible: (!mainItem.callCore || mainItem.callEnded) && mainItem.startCallAvailable
                style: ButtonStyle.main
                text: qsTr("Start call")
                textFormat: Text.PlainText
                Accessible.name: qsTr("Start a call for real-time text")
                onClicked: mainItem.startCallRequested()
            }
        }
		Text {
			Layout.fillWidth: true
			visible: text.length > 0
			text: mainItem.callCore ? mainItem.callCore.realtimeTextError : ""
			textFormat: Text.PlainText
			wrapMode: Text.Wrap
			color: DefaultStyle.danger_500_main
			font.pixelSize: Utils.getSizeWithScreenRatio(13)
			Accessible.name: text
		}
		Text {
			Layout.fillWidth: true
			visible: !!mainItem.callCore && mainItem.callCore.realtimeTextHistoryTrimmed
			text: qsTr("Earlier text is no longer shown because the conversation view reached its limit.")
			textFormat: Text.PlainText
			wrapMode: Text.Wrap
			font.pixelSize: Utils.getSizeWithScreenRatio(12)
			Accessible.name: text
		}
        ListView {
            id: timeline
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: Utils.getSizeWithScreenRatio(10)
            model: bubbleModel
            property bool followTail: true
            Accessible.role: Accessible.List
            Accessible.name: qsTr("Real-time text chat bubbles")
            Control.ScrollBar.vertical: ScrollBar { policy: Control.ScrollBar.AsNeeded }
            onContentYChanged: {
                if (!mainItem.synchronizingTimeline || moving || dragging || flicking) followTail = atYEnd
            }
            onHeightChanged: {
                if (followTail) Qt.callLater(function() { timeline.positionViewAtEnd() })
            }
            delegate: Item {
                id: messageItem
                required property int messageId
                required property bool outgoing
                required property string body
                required property bool committed
                width: timeline.width
                height: bubble.height + Utils.getSizeWithScreenRatio(4)
                Accessible.role: Accessible.ListItem
                Accessible.name: (outgoing ? qsTr("You") : mainItem.conversationTitle || qsTr("Other side"))
                    + ", " + body + (committed ? "" : ", " + qsTr("Live text"))
                TextMetrics { id: messageMetrics; text: messageItem.body; font: messageText.font }
                Rectangle {
                    id: bubble
                    readonly property real inset: Utils.getSizeWithScreenRatio(10)
                    width: Math.min(timeline.width * 0.82, Math.max(Utils.getSizeWithScreenRatio(95), messageMetrics.advanceWidth + 2 * inset))
                    height: messageContent.implicitHeight + 2 * inset
                    x: messageItem.outgoing ? timeline.width - width - Utils.getSizeWithScreenRatio(9) : Utils.getSizeWithScreenRatio(9)
                    radius: Utils.getSizeWithScreenRatio(8)
                    color: mainItem.darkTheme ? (messageItem.outgoing ? "#144f3a" : "#273242")
                        : (messageItem.outgoing ? "#ddf8ea" : "#f5f7fb")
                    border.color: mainItem.darkTheme ? (messageItem.outgoing ? "#1d8d68" : "#3f536d")
                        : (messageItem.outgoing ? "#a7d8bd" : "#d5dde7")
                    border.width: Utils.getSizeWithScreenRatio(1)
                    Canvas {
                        width: Utils.getSizeWithScreenRatio(9)
                        height: Utils.getSizeWithScreenRatio(16)
                        x: messageItem.outgoing ? bubble.width - 1 : 1 - width
                        y: Utils.getSizeWithScreenRatio(10)
                        property color fillColor: bubble.color
                        property color outlineColor: bubble.border.color
                        onFillColorChanged: requestPaint()
                        onOutlineColorChanged: requestPaint()
                        onPaint: {
                            var context = getContext("2d")
                            context.clearRect(0, 0, width, height)
                            var edge = messageItem.outgoing ? 0 : width
                            var tip = messageItem.outgoing ? width : 0
                            context.beginPath()
                            context.moveTo(edge, 0); context.lineTo(tip, height / 2); context.lineTo(edge, height)
                            context.closePath(); context.fillStyle = outlineColor; context.fill()
                            context.beginPath()
                            context.moveTo(edge, 2); context.lineTo(messageItem.outgoing ? width - 2 : 2, height / 2)
                            context.lineTo(edge, height - 2); context.closePath(); context.fillStyle = fillColor; context.fill()
                        }
                    }
                    ColumnLayout {
                        id: messageContent
                        x: bubble.inset
                        y: bubble.inset
                        width: bubble.width - 2 * bubble.inset
                        spacing: Utils.getSizeWithScreenRatio(4)
                        TextEdit {
                            id: messageText
                            Layout.fillWidth: true
                            text: messageItem.body.length > 0 ? messageItem.body : " "
                            textFormat: TextEdit.PlainText
                            readOnly: true
                            selectByMouse: true
                            wrapMode: TextEdit.Wrap
                            color: mainItem.darkTheme ? "#f9fafb" : "#111827"
                            font.family: DefaultStyle.defaultFont
                            font.pixelSize: Typography.p1.pixelSize
                            font.weight: Typography.p1.weight
                            Accessible.name: messageItem.body
                        }
                        Text {
                            Layout.fillWidth: true
                            text: messageItem.committed ? (messageItem.outgoing ? qsTr("You") : qsTr("Received")) : qsTr("Typing…")
                            textFormat: Text.PlainText
                            color: mainItem.darkTheme ? "#b6c2d1" : "#53657c"
                            font.pixelSize: Utils.getSizeWithScreenRatio(11)
                        }
                    }
                }
            }
            Text {
                anchors.centerIn: parent
                width: parent.width * 0.8
                visible: timeline.count === 0
                text: qsTr("Live text will appear here in chat bubbles.")
                textFormat: Text.PlainText
                wrapMode: Text.Wrap
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: Utils.getSizeWithScreenRatio(14)
            }
        }
		Control.ScrollView {
			id: editorView
			Layout.fillWidth: true
			Layout.preferredHeight: Utils.getSizeWithScreenRatio(65)
			Layout.minimumHeight: Utils.getSizeWithScreenRatio(45)
			contentWidth: availableWidth
			clip: true
			Control.ScrollBar.horizontal.policy: Control.ScrollBar.AlwaysOff
			Control.TextArea {
				id: editor
				width: editorView.availableWidth
				enabled: mainItem.canType
				selectByMouse: true
				activeFocusOnTab: true
				textFormat: TextEdit.PlainText
				wrapMode: TextEdit.Wrap
				placeholderText: qsTr("Type here. Text is sent immediately.")
				placeholderTextColor: DefaultStyle.placeholders
				padding: Utils.getSizeWithScreenRatio(9)
				color: DefaultStyle.main2_700
				font.family: DefaultStyle.defaultFont
				font.pixelSize: Typography.p1.pixelSize
				font.weight: Typography.p1.weight
				Accessible.name: qsTr("Real-time text input")
				Accessible.description: qsTr("Each character is sent while typing. Press Enter to start a new bubble.")
				background: Rectangle {
					color: editor.enabled ? DefaultStyle.grey_0 : DefaultStyle.grey_200
					radius: Utils.getSizeWithScreenRatio(18)
					border.width: editor.activeFocus ? Utils.getSizeWithScreenRatio(2) : 0
					border.color: DefaultStyle.main1_500_main
				}
				onTextChanged: {
					if (mainItem.changingEditor || !activeFocus || !mainItem.canType) return
					// RTT commits lines explicitly; paste keeps its text without committing a partial line.
					var singleLine = text.replace(/\r\n|[\r\n\u2028\u2029]/g, " ")
					mainItem.multilinePasteFlattened = singleLine !== text
					if (mainItem.multilinePasteFlattened) mainItem.setEditorText(singleLine)
					mainItem.callCore.sendRealtimeText(singleLine)
				}
				Keys.onPressed: (event) => {
					if ((event.key === Qt.Key_Enter || event.key === Qt.Key_Return) && !inputMethodComposing) {
						event.accepted = true
						if (!event.isAutoRepeat && mainItem.canType) mainItem.callCore.commitRealtimeText()
					}
				}
			}
		}
		Text {
			Layout.fillWidth: true
			visible: mainItem.multilinePasteFlattened
			text: qsTr("Pasted line breaks were replaced with spaces.")
			textFormat: Text.PlainText
			wrapMode: Text.Wrap
			font.pixelSize: Utils.getSizeWithScreenRatio(12)
			Accessible.name: text
		}
		RowLayout {
			Layout.fillWidth: true
			Text {
				Layout.fillWidth: true
				text: qsTr("Enter starts a new bubble.")
				textFormat: Text.PlainText
				wrapMode: Text.Wrap
				font.pixelSize: Utils.getSizeWithScreenRatio(12)
			}
			SmallButton {
				style: ButtonStyle.main
				text: qsTr("New line")
				textFormat: Text.PlainText
				enabled: mainItem.canType
				Accessible.name: qsTr("Start a new real-time text bubble")
				onClicked: mainItem.callCore.commitRealtimeText()
			}
		}
	}
}
