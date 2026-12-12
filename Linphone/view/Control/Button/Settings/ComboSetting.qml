import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Linphone
import 'qrc:/qt/qml/Linphone/view/Control/Tool/Helper/utils.js' as Utils

ComboBox {
	id: mainItem
    Layout.preferredHeight: Utils.getSizeWithScreenRatio(49)
	property string propertyName
	
	property var propertyOwner
	property var propertyOwnerGui
	property alias entries: mainItem.model
	oneLine: true
	Binding {
		target: mainItem
		property: "currentIndex"
		value: {
			var owner = mainItem.propertyOwnerGui ? mainItem.propertyOwnerGui.core : mainItem.propertyOwner
			if (!owner || !mainItem.model) return -1
			return Utils.findIndex(mainItem.model, function (entry) {
				return Utils.equalObject(entry, owner[mainItem.propertyName])
			})
		}
		restoreMode: Binding.RestoreNone
	}
	onActivated: (index) => {
		var owner = mainItem.propertyOwnerGui ? mainItem.propertyOwnerGui.core : mainItem.propertyOwner
		if (!owner) return
		if (!Utils.equalObject(mainItem.currentValue, owner[mainItem.propertyName])) {
			owner[mainItem.propertyName] = mainItem.currentValue
		}
	}
}
