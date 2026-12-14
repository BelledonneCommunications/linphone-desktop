import {App} from "app.js";
import {CallPage} from "callPage.js";
import {CallWindow} from "callWindow.js";
import {DialerPage} from "dialerPage.js";
import {LoginPage} from "loginPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import * as L from "squishlib.js";
import {WelcomePage} from "welcomePage.js";

Given("the new call page is displayed", function() {
    // var accountTest = provisionedAccount("TEST");
    var ctxTest = App.launchInstance("test");
    WelcomePage.skipIfPresent();
    // LoginPage.enterCredentials("desktop", "secret");
    App.withInstance(ctxTest,
                     function() { test.verify(MainPage.waitLoaded(), "Test user ready"); });
    CallPage.open();
    L.clickNamed("newCallButton");
    test.verify(CallPage.newCallFormVisible(), "New call form is displayed");
});

When("the user calls a contact from the list", function(context) {
    var contactList = L.waitForNamed("contactList", 3000);
    test.verify(contactList.count != 0, "Contact list is not empty");
    var addressCalled = CallPage.getFirstContactAddress();
    test.log("Call address " + addressCalled);
    CallPage.clickFirstContact()
    context.userData["addressCalled"] = addressCalled;
});

Then("a call with this contact starts", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.verify(CallWindow.startedTo(addressCalled), "Call with " + addressCalled + " started");
    snooze(2);
    CallWindow.endCallIfAny();
});

When("the user search a contact", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.log("Address to search " + addressCalled);
    CallPage.filterNewCallList(addressCalled);
});

Then("the contact list is filtered with the search", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.log("List filtered with " + addressCalled);
    test.verify(CallPage.newCallListIsFilteredWith(addressCalled),
                "New call list filtered with " + addressCalled);
});

Step("the contact list has been filtered with a search", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.verify(CallPage.newCallListIsFilteredWith(addressCalled),
                "New call list filtered with " + addressCalled);
});

When("the user empties the search", function(context) { CallPage.emptyNewCallListFilter(); });

Then("the search is empty", function(context) {
    var field = L.waitForNamed("newCallSearchBar", 10000).textField;
    if (!field)
        test.fatal("New-call search field not found");
    test.log("text in search bar is " + field.text);
    test.verify(field.text == "", "Search is empty");
});

Step("the contact list is not filtered anymore", function(context) {
    var addressCalled = context.userData["addressCalled"];
    test.log("search address " + addressCalled);
    test.verify(!CallPage.newCallListIsFilteredWith(addressCalled),
                "Contact list is not filtered anymore");
});

When("the user opens the numeric pad", function() { DialerPage.open(); });

Then("the numeric pad is displayed", function() { test.verify(DialerPage.keypadOpened(3000)); });

Given("the numeric pad is open", function() {
    DialerPage.open();
    test.verify(DialerPage.keypadOpened(3000));
});

When("the user compose a number with the numeric pad", function(context) {
    var inputNumber = "4";
    DialerPage.clearInput();
    DialerPage.dialOnKeypad(inputNumber);
    context.userData["inputNumber"] = inputNumber;
});

Then("the number composed is shown", function(context) {
    var inputNumber = context.userData["inputNumber"];
    test.log("verify number has been dialled :" + inputNumber);
    test.log("numpad text field contains :" + DialerPage.inputText());
    test.verify(inputNumber == DialerPage.inputText(), "Number dialled is shown");
});

Step("the user has dialled a number", function(context) {
    DialerPage.dialOnKeypad("4");
    var inputText = DialerPage.inputText();
    test.log("user has dialled " + inputText);
    test.verify(inputText != "", "User has dialled " + inputText);
});

When("the user deletes one character", function(context) {
    var inputNumber = DialerPage.inputText();
    context.userData["inputNumber"] = inputNumber;
    DialerPage.pressDeleteButton();
});

Then("the number composed is updated", function(context) {
    var inputNumber = context.userData["inputNumber"];
    test.verify(DialerPage.inputText() != inputNumber, "Number composed has been updated");
});

When("the user starts a call from the numeric pad", function(context) {
    var number = "0123456789";
    DialerPage.clearInput();
    DialerPage.dialOnKeypad(number);
    context.userData["inputNumber"] = number;
    test.compare(DialerPage.inputText(), number, "Number dialed on the keypad");
    DialerPage.pressCallButton();
});

Then("a call is started to the number entered", function(context) {
    var inputNumber = context.userData["inputNumber"];
    test.verify(CallWindow.startedTo(inputNumber, 20000), "Call started");
    if (!CallWindow.startedTo(inputNumber, 20000))
        test.fatal("The call to " + inputNumber + " did not start");
    CallWindow.endCallIfAny();
});

When("the user navigates to the new group call page",
     function() { L.clickNamed("groupCreationButton", 5000); });

Then("the group call creation form is displayed",
     function() { L.waitForNamed("groupCallItem", 5000); });
