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
function ph(o) {
    try {
        return o.placeholderText ? String(o.placeholderText) : "";
    } catch (e) {
        return "";
    }
}

function describe(o) {
    var p = object.properties(o);
    return "type=" + p["type"] + " objectName=" + p["objectName"] + " id=" + p["id"];
}

export var CallPage = {
    isVisible : function(t) { return L.waitForNamed("callPage", t);},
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
        history.isFilteredByAddress(address);
        var filtered = history.callHistoryFilteredByAddress;
        test.log("history filtered by address " + address + " ? ");
        test.log(filtered);
        return filtered;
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
        contactList.isFilteredByAddress(address)
        var filtered = contactList.contactListFilteredByAddress;
        test.log("resultat bis " + filtered);
        return filtered;
    },
    getFirstContactAddress : function() {
        var contactList = L.waitForNamed("contactList", 3000);
        var props = object.properties(contactList);
        test.log("showFavorites=" + props["showFavorites"] + " testInt=" + props["testInt"] +
                 " firstContactAddress=" + props["firstContactAddress"]);
        test.verify(contactList != null && contactList.count > 0);
        test.log("firstContactAddress" + contactList.firstContactAddress);
        contactList.getFirstContactAddress();
        return addr;
    },
    clickFirstContact : function() {
        var contactList = L.waitForNamed("contactList", 3000);
        test.verify(contactList.count != 0, "Contact list is not empty");
        test.log("contact list count " + contactList.count);
        var firstContact = contactList.getFirstContact();
        firstContact.clicked(undefined);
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
