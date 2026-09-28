import {App} from "app.js";
import {LoginPage} from "loginPage.js";
import {MainPage} from "mainPage.js";
import * as L from "squishlib.js";
import {Utils} from "utils.js";
import {WelcomePage} from "welcomePage.js";

function clearFormFields() {
    var username = L.waitForNamed("usernameEdit", 10000);
    username.text = "";
    var pwd = L.waitForNamed("passwordEdit", 10000);
    pwd.text = "";
}

Given("the user is on the login screen", function(scenarioContext) {
    Utils.renameRcFile();
    App.launch();
    WelcomePage.skipIfPresent();
    test.verify(LoginPage.isVisible(30000), "Linphone is on login page");
});

Given("the user provides |any| on the login screen", function(scenarioContext, providedFields) {
    clearFormFields();
    switch (providedFields) {
    case "no information":
        // ne rien saisir
        break;
    case "only the username":
        type(L.waitForNamed("usernameEdit", 10000), "someuser");
        break;
    case "only the password":
        type(L.waitForNamed("passwordEdit", 10000), "somepassword");
        break;
    default:
        test.fail("Case not handled : " + providedFields);
    }
});

Then("the user cannot sign in", function(scenarioContext) {
    snooze(5);
    test.verify(!LoginPage.canSignIn(), "Connection button is disabled");
});

Given("the user provides well-formed but invalid Linphone account credentials",
      function(scenarioContext, providedFields) {
          clearFormFields();
          type(L.waitForNamed("usernameEdit", 10000), "someuser");
          type(L.waitForNamed("passwordEdit", 10000), "somepassword");
      });

When("the user signs in", function(scenarioContext) { LoginPage.signIn(); });

Then("the user is informed that the credentials are incorrect",
     function(scenarioContext) { test.verify(LoginPage.signInFailed(), "Sign in failed"); });

Step("the user is not logged in",
     function() { test.verify(LoginPage.isVisible(5000), "Linphone is on login page"); });

Given("the user provides valid Linphone account credentials",
      function(scenarioContext, providedFields) {
          clearFormFields();
          type(L.waitForNamed("usernameEdit", 10000), "gaelletest2");
          type(L.waitForNamed("passwordEdit", 10000), "azertyuiop");
      });

Then("the user is logged in with the Linphone account",
     function() { test.verify(MainPage.isVisible(5000), "Linphone is on main page"); });