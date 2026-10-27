import {App} from "app.js";
import {CallPage} from "callPage.js";
import {CallWindow} from "callWindow.js";
import {DialerPage} from "dialerPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import * as L from "squishlib.js";
import {WelcomePage} from "welcomePage.js";

Given("Linphone is showing the new group call form", function() {
    App.launch();
    WelcomePage.skipIfPresent();
    CallPage.open();
    if (!CallPage.newCallFormVisible() && !CallPage.newGroupCallFormVisible()) {
        if (!CallPage.newCallFormVisible())
            L.clickNamed("newCallButton", 3000);
        L.clickNamed("groupCreationButton", 3000);
    }
    test.verify(CallPage.newGroupCallFormVisible(), "New group call form is displayed");
});

When("the user starts a group call without a group name",
     function() { L.clickNamed("groupCallButton", 100); });

Then("the user is informed that a name must be given to the group", function(context) {
    var errorPopup = L.waitForNamed("informationPopup", 1000);
    test.verify(errorPopup != null && !errorPopup.isSuccess, "Error popup is displayed");
});

Step("the call is not launched", function(context) {
    callsWin = waitForObject("callsWindow", 5000);
    test.verify(callsWin == null, "Calls window did not appear");
});

When("the user starts a group call without participants", function(context) {
    var groupName = L.waitForNamed("groupName");
    if (!groupName) {
        test.fatal("Group name field has not been found");
    } else {
        groupName.text = "Group call";
        L.clickNamed("groupCallButton");
    }
});

Then("the user is informed that at least one participant must be added to the group",
     function(context) {
         var errorPopup = L.waitForNamed("informationPopup");
         test.verify(errorPopup != null && !errorPopup.isSuccess, "Error popup is displayed");
     });

When("the user enter a filter in the contact list", function(context) {
    var contactList = L.waitForNamed("contactList");
    if (!contactList) {
        test.fatal("contact list not found");
    } else {
        var contactList = L.waitForNamed("contactList", 3000);
        test.verify(contactList.count != 0, "Contact list is not empty");
        var addressCalled = contactList.getFirstContactAddress();
        CallPage.filterNewCallList(addressCalled);
        context.userData["addressCalled"] = addressCalled;
    }
});

Then("the contact list only shows the contacts corresponding to the filter", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.log("List filtered with " + addressCalled);
    test.verify(CallPage.newCallListIsFilteredWith(addressCalled),
                "Contact list filtered with " + addressCalled);
});

When("the user select at least one participant", function(context) {
    var contactList = L.waitForNamed("contactList");
    if (!contactList) {
        test.fatal("contact list not found");
    } else {
        context.userData["groupName"] = contactList.getFirstContactAddress();
        contactList.clickFirstContact();
    }
});

Step("the user enters a name for the call", function(context) {
    var groupName = L.waitForNamed("groupName");
    if (!groupName) {
        test.fatal("Group name field has not been found");
    } else {
        groupName.text = "Group call with 1 participant";
        test.verify(groupName.text != "", "Group name has been defined");
        context.userData["groupName"] = groupName.text;
    }
});

Step("the user starts the call", function(context) { L.clickNamed("groupCallButton"); });

Then("a group call starts with the name given by the user", function() {
    var groupName = context.userData["groupName"];
    callsWin = waitForObject("callsWindow", 5000);
    if (!callsWin)
        test.fatal("Calls window has not been open");
    else {
        var title = CallWindow.getConferenceTitle();
        test.verify(callWindow != null && groupName == title,
                    "A group call has started with title " + title);
        CallWindow.endCallIfAny();
    }
});

Step("the users chosen are receiving the call notification", function() {

});
