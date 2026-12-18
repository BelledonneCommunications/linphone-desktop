import * as L from "squishlib.js";
import {tr} from "translate.js";

function cnn(o) {
    try {
        return className(o);
    } catch (e) {
        return "";
    }
}
function tx(o) {
    try {
        return o.text ? String(o.text) : "";
    } catch (e) {
        return "";
    }
}

export var CallPage = {
    isVisible : function(t) { return L.waitForNamed("callPage", t);},
    open : function() {
        L.clickLabel(tr("MainLayout", "bottom_navigation_contacts_label"), 15000);
        snooze(1.5);
    },
    callHistoryVisible : function(t) { return L.waitForNamed("historyListItem", t);},
    newCallFormVisible : function(t) { return L.waitForNamed("newCallItem", t);},
    newGroupCallFormVisible : function(t) { return L.waitForNamed("groupCallItem", t);},
    callHistoryEmpty : function(t) {
        var history = L.waitForNamed("historyListView", t);
        test.log("Call history count " + history.count)
        return history.count == 0;
    },
    callHistoryCount : function(t) {
        var history = L.waitForNamed("historyListView", t);
        test.log("Call history count " + history.count)
        return history.count;
    },
    callHistoryContains : function(address, t) {
        var history = L.waitForNamed("historyListView", t);
        history.containsUserAddress(address);
        var contains = history.callHistoryContainsAddress;
        test.log("history contains address " + address + " ? ");
        test.log(contains);
        return contains;
    },
    callHistoryFilteredWith : function(address, t) {
        var history = L.waitForNamed("historyListView", t);
        var rows = [];
        waitFor(function() {
            rows = L.findAllIn(
                history, function(o) { return o.objectName == "callHistoryEntry" && o.visible; });
            return rows.length > 0;
        }, 10000);
        for (var i = 0; i < rows.count; ++i) {
            if (!rows[i].addressFromFilter.includes(address)) {
                test.log("not filtered with address " + address);
                return false
            }
        }

        test.log("filtered with address " + address);
        return true;
    },
    selectHistoryLine : function(index, t) {
        var history = L.waitForNamed("historyListView", t);
        var item = history.itemAtIndex(index);
        mouseClick(item);
        return item;
    },
    getHistoryLineAddress : function(index, t) {
        var item = CallPage.selectHistoryLine(index);
        test.log("Get address at index " + index + ": " + item.address);
        return item.address;
    },
    getContactDetailAddress : function(t) {
        var contactDetail = L.waitForNamed("contactDetail", t);
        test.log("Get contact detail address: " + contactDetail.contactAddress);
        return contactDetail.contactAddress;
    },
    open : function() { L.click(tr("MainLayout", "bottom_navigation_calls_label"), 3000);},
    filterNewCallList : function(address) {
        var field = L.waitForNamed("newCallSearchBar", 5000).textField;
        if (!field)
            test.fatal("New-call search field not found");
        L.fill(field, address);
    },
    filterNewGroupCallList : function(address) {
        var field = L.waitForNamed("addParticipantsFormSearchBar", 5000).textField;
        if (!field)
            test.fatal("New group call search field not found");
        L.fill(field, address);
    },
    emptyNewCallListFilter : function() { L.clickNamed("newCallSearchBarClearTextButton");},
    newCallListIsFilteredWith : function(address) {
        var contactList = L.waitForNamed("contactList", 3000);

        var rows = [];
        waitFor(function() {
            rows = L.findAllIn(
                contactList, function(o) { return o.objectName == "contactRowItem" && o.visible; });
            return rows.length > 0;
        }, 10000);

        if (rows.length <= 1)
            return true;

        test.log("search " + address + " in " + rows.length + " rows");
        for (var i = 0; i < rows.length; ++i) {
            var item = rows[i];
            test.log("row " + i + " is " + item.objectName + " | " + className(item));
            test.log(item.addressFromFilter);
            if (!item.addressFromFilter.indexOf(address) != -1) {
                test.log("not filtered with address " + address);
                return false
            }
        }

        test.log("filtered with address " + address);
        return true;
    },
    getFirstContactRow : function() {
        var contactList = L.waitForNamed("contactList", 3000);

        var rows = [];
        waitFor(function() {
            rows = L.findAllIn(
                contactList, function(o) { return o.objectName == "contactRowItem" && o.visible; });
            return rows.length > 0;
        }, 10000);

        test.log("contact rows found = " + rows.length);
        if (rows.length == 0)
            return null;

        return rows[0];
    },
    getFirstContactAddress : function() {
        var firstRow = CallPage.getFirstContactRow();
        if (!firstRow) {
            test.fatal("First contact row not found");
        }

        var contactAddress = firstRow.addressFromFilter;
        if (!contactAddress) {
            test.log("NO ADDRESS, check default one")
            contactAddress = firstRow.searchResultItem.core.defaultAddress;
        }

        test.verify(contactAddress, "Address of first contact row is not empty");
        return String(contactAddress);
    },
    clickFirstContact : function() {
        var row = CallPage.getFirstContactRow();
        mouseClick(row);
    },
    callAddress : function(address) {
        var row = L.waitFor(function(o) {
            return o.visible && tx(o).indexOf(address) >= 0 && /Text_QMLTYPE/.test(cnn(o));
        }, 10000);
        if (!row)
            test.fatal("Call suggestion for " + address + " not found");
        mouseClick(row);
        snooze(2);
    },
    callBySip : function(account) {
        L.clickNamed("newCallButton", 3000);
        snooze(1);
        var field = L.waitForNamed("newCallSearchBar", 5000).textField;
        if (!field)
            test.fatal("New-call search field not found");
        L.fill(field, account.identity);
        snooze(2);
        var row = L.waitFor(function(o) {
            return o.visible && tx(o).indexOf(account.username) >= 0 && /Text_QMLTYPE/.test(cnn(o));
        }, 10000);
        if (!row)
            test.fatal("Call suggestion for " + account.identity + " not found");
        mouseClick(row);
        snooze(2);
    },
    accept : function() {
        L.click(tr("NotificationReceivedCall", "dialog_accept"), 20000);
        snooze(1);
    },
    waitConnected : function(t) {
        return L.waitFor(function(o) { return o.visible && /^[0-9][0-9]:[0-9][0-9]$/.test(tx(o)); },
                         t || 25000) != null;
    }
};
