import {App} from "app.js";
import {CallPage} from "callPage.js";
import {CallWindow} from "callWindow.js";
import {DialerPage} from "dialerPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import * as L from "squishlib.js";
import {tr} from "translate.js";
import {WelcomePage} from "welcomePage.js";

Given("Linphone is showing the new group call form", function(context) {
    if (!App.windowVisible())
        App.launchInstance("test");
    WelcomePage.skipIfPresent();
    CallPage.open();
    if (!CallPage.newCallFormVisible(2000) && !CallPage.newGroupCallFormVisible(2000)) {
        if (!CallPage.newCallFormVisible(2000))
            L.clickNamed("newCallButton", 3000);
        L.clickNamed("groupCreationButton", 3000);
    }
    test.verify(CallPage.newGroupCallFormVisible(), "New group call form is displayed");
});

When("the user starts a group call without a group name", function(context) {
    L.clickNamed("groupCallButton", 100);
    context.userData = {};
    context.userData["noNamePopupfound"] = waitFor(function() {
        var popupDescription = L.waitForNamed("infoPopupDescription", 2000);
        test.log("popup description is " + (popupDescription ? popupDescription.text : "NULL"));
        return (popupDescription &&
                popupDescription.text == tr("CallPage", "group_call_error_must_have_name"));
    }, 5000);
    test.log("popup appeared : " + context.userData["noNamePopupfound"]);
});

Then("the user is informed that a name must be given to the group", function(context) {
    test.verify(context.userData["noNamePopupfound"],
                "Name must be provided popup has been displayed");
    context.userData["noNamePopupfound"] = false;
});

Step("the call is not launched", function(context) {
    callsWin = L.waitForNamed("callsWindow", 5000);
    test.verify(callsWin == null, "Calls window did not appear");
});

When("the user starts a group call without participants", function(context) {
    L.clickNamed("groupCallButton", 100);
    var groupName = L.waitForNamed("groupName");
    if (!groupName) {
        test.fatal("Group name field has not been found");
    } else {
        L.fill(groupName, "Group call");
        L.clickNamed("groupCallButton");
        context.userData["noParticipantPopupFound"] = waitFor(function() {
            var popupDescription = L.waitForNamed("infoPopupDescription", 5000);
            var popupText = popupDescription.text;
            test.log("popup description is " + popupText);
            return (popupText == tr("CallPage", "group_call_error_no_participant"));
        }, 5000);
    }
});

Then("the user is informed that at least one participant must be added to the group",
     function(context) {
         test.verify(context.userData["noParticipantPopupFound"],
                     "No participant popup has been displayed");
         context.userData["noParticipantPopupFound"] = false;
     });

When("the user enter a filter in the contact list", function(context) {
    var contactList = L.waitForNamed("contactList", 3000);
    if (!contactList) {
        test.fatal("contact list not found");
    } else {
        test.verify(contactList.count != 0, "Contact list is not empty");
        var addressCalled = CallPage.getFirstContactAddress();
        test.log("Address to filter " + addressCalled);
        CallPage.filterNewGroupCallList(addressCalled);
        context.userData["addressCalled"] = addressCalled;
    }
});

Then("the contact list only shows the contacts corresponding to the filter", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.log("List filtered with " + addressCalled);
    var isFiltered = CallPage.newCallListIsFilteredWith(addressCalled);
    test.verify(isFiltered, "Contact list filtered");
});

When("the user has selected at least one participant", function(context) {
    var contactList = L.waitForNamed("contactList");
    if (!contactList) {
        test.fatal("contact list not found");
    } else {
        CallPage.clickFirstContact();
    }
});

Given("the user did not enter a name for the call", function() {
    var groupName = L.waitForNamed("groupName");
    if (!groupName) {
        test.fatal("Group name field has not been found");
    } else {
        L.fill(groupName, "");
    }
});

Then("the user is asked to enter a name for the group call", function(context) {
    test.verify(context.userData["noNamePopupfound"],
                "Name must be provided popup has been displayed");
    context.userData["noNamePopupfound"] = false;
});

Given("the user has selected at least one participant", function(context) {
    var contactList = L.waitForNamed("contactList");
    if (!contactList) {
        test.fatal("contact list not found");
    } else {
        CallPage.clickFirstContact();
    }
});

When("the user enters a name for the group call", function(context) {
    var groupName = L.waitForNamed("groupName");
    if (!groupName) {
        test.fatal("Group name field has not been found");
    } else {
        groupName.text = "Group call with 1 participant";
        test.verify(groupName.text != "", "Group name has been defined");
        context.userData["groupName"] = groupName.text;
    }
});

Step("the user starts the call", function(context) {
    L.clickNamed("groupCallButton");
    context.userData["noNamePopupfound"] = waitFor(function() {
        var popupDescription = L.waitForNamed("infoPopupDescription", 2000);
        test.log("popup description is " + (popupDescription ? popupDescription.text : "NULL"));
        return (popupDescription &&
                popupDescription.text == tr("CallPage", "group_call_error_must_have_name"));
    }, 5000);
});

Then("a group call starts with the name given by the user", function(context) {
    var groupName = context.userData["groupName"];
    callsWin = waitForObject("callsWindow", 5000);
    if (!callsWin)
        test.fatal("Calls window has not been open");
    else {
        var title = CallWindow.getConferenceTitle();
        test.verify(callsWin != null && groupName == title,
                    "A group call has started with title " + title);
        CallWindow.endCallIfAny();
    }
});
