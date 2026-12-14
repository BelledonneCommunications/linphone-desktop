import {App} from "app.js";
import {CallPage} from "callPage.js";
import {CallWindow} from "callWindow.js";
import {ContactsPage} from "contactsPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import * as L from "squishlib.js";
import {WelcomePage} from "welcomePage.js";

Given("the call history is not displayed at the moment", function(scenarioContext) {
    var accountTest = provisionedAccount("TEST");
    var ctxTest = App.launchInstance("test");
    WelcomePage.skipIfPresent();
    App.withInstance(ctxTest,
                     function() { test.verify(MainPage.waitLoaded(), "Test user ready"); });
    if (!test.verify(MainPage.isVisible(3000), "Linphone is on main page")) {
        test.fatal("App must be on main page to start test, abort.");
    }
    if (!CallPage.isVisible()) {
        CallPage.open();
        test.verify(CallPage.isVisible(30000), "Linphone is on call page");
    }
});

Step("the user navigates to the call history page", function(context) { CallPage.open(); });

Then("the call history is displayed", function(context) {
    var callHistoryDisplayed =
        test.verify(CallPage.callHistoryVisible(30000), "Linphone is on call history");
    if (!callHistoryDisplayed)
        test.fatal("Call history is not displayed, cannot continue.");
});

Given(
    "the call history is displayed",
    function() { test.verify(CallPage.callHistoryVisible(30000), "Linphone is on call history"); });

Step("the call history is not empty", function() {
    if (CallPage.callHistoryEmpty(30000)) {
        var accountB = provisionedAccount("B");
        CallPage.callBySip(accountB);
        CallWindow.endCallIfAny()
    }
    test.verify(!CallPage.callHistoryEmpty(30000), "Call history is not empty");
});

When("the user choose a call with a user in the list",
     function() { CallPage.selectHistoryLine(0); });

Then("the call history with this user is displayed", function() {
    var detailAddress = CallPage.getContactDetailAddress(3000);
    var historyLineAddress = CallPage.getHistoryLineAddress(0, 3000);
    test.verify(detailAddress == historyLineAddress);
});

Given("the user did multiple calls with different people", function(context) {
    if (CallPage.callHistoryCount() < 2) {
        var accountA = provisionedAccount("A");
        context.userData['accountA'] = accountA;
        CallPage.callBySip(accountA);
        CallWindow.endCallIfAny()
        CallPage.callBySip(accountA);
        CallWindow.endCallIfAny()
        var accountB = provisionedAccount("B");
        CallPage.callBySip(accountB);
        CallWindow.endCallIfAny()
    }
});
Step("the call history with a person is displayed", function(context) {
    CallPage.selectHistoryLine(0);
    var historyLineAddress = CallPage.getHistoryLineAddress(0, 3000);
    context.userData['selectedAddress'] = historyLineAddress;
});
When("the user deletes the call history with this person", function(context) {
    L.clickNamed("detailOptions");
    L.clickNamed("deleteHistoryButton");
    L.clickNamed("firstButton");
    snooze(2);
});
Then("the call history does not contain any calls with this person anymore", function(context) {
    var historyLineAddress = context.userData['selectedAddress'];
    test.log("history address to search" + historyLineAddress);
    test.verify(!CallPage.callHistoryContains(historyLineAddress, 3000));
});

When("the user search an existing call", function(context) {
    var accountA = provisionedAccount("A");
    var searchUsername = accountA.username;
    CallPage.callBySip(accountA);
    CallWindow.endCallIfAny();
    snooze(1);
    context.userData['searchUsername'] = searchUsername;
    var field = L.waitForNamed("newCallSearchBar", 10000).textField;
    if (!field)
        test.fatal("New-call search field not found");
    L.fill(field, searchUsername);
});
Then("all the call corresponding to the research are shown", function(context) {
    var searchUsername = context.userData['searchUsername'];
    test.verify(CallPage.callHistoryFilteredWith(searchUsername, 3000));
});

When("the user search a non existing call", function() {
    var field = L.waitForNamed("newCallSearchBar", 10000).textField;
    if (!field)
        test.fatal("New-call search field not found");
    L.fill(field, "usernamenotpresentinhistory");
});
Then("no corresponding calls to the research are shown",
     function() { test.verify(CallPage.callHistoryEmpty()); });

When("the user deletes the entire history", function() {
    L.clickNamed("removeHoleHistoryPopupButton");
    L.clickNamed("removeHoleHistoryMenuButton");
    L.clickNamed("firstButton");
    snooze(2);
});
Then("the history is empty", function() { test.verify(CallPage.callHistoryEmpty()); });
When("the user navigates to new call", function() { L.clickNamed("newCallButton"); });
Then("the new call page is displayed",
     function() { test.verify(CallPage.newCallFormVisible(), "New call form is displayed"); });
