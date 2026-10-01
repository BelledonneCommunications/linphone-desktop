import {App} from "app.js";
import {CallPage} from "callPage.js";
import {CallWindow} from "callWindow.js";
import {DialerPage} from "dialerPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import * as L from "squishlib.js";
import {WelcomePage} from "welcomePage.js";

OnFeatureStart("Linphone is showing the new group call form", function() {
    App.launch();
    WelcomePage.skipIfPresent();
    CallPage.open();
    L.clickNamed("newCallButton");
    snooze(1);
    L.clickNamed("groupCreationButton");
    test.verify(CallPage.newCallFormVisible(), "New call form is displayed");
});

When("the user starts a group call without a group name", function() {

});
Then("the user is informed that a name must be given to the group", function() {

});
Step("the call is not launched", function() {

});

When("the user starts a group call without participants", function() {

});
Then("the user is informed that at least one participant must be added to the group", function() {

});

When("the user enter a filter in the contact list", function() {

});
Then("the contact list only shows the contacts corresponding to the filter", function() {

});

When("the user select at least one participant", function() {

});
Step("the user enters a name for the call", function() {

});
Step("the user starts the call", function() {

});
Then("a group call starts with the name given by the user", function() {

});
Step("the users chosen are receiving the call notification", function() {

});
