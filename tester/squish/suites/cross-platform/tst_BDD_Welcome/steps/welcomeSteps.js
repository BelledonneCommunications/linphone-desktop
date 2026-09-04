import {App} from "app.js";
import {LoginPage} from "loginPage.js";
import {Utils} from "utils.js";
import {WelcomePage} from "welcomePage.js";

function ensureWelcomePageDisplay() {
    var appContext = applicationContext("linphone");
    if (!WelcomePage.isVisible(10000)) {
        mainWin = waitForObject("mainWindow", 10000);
        mainWin.ensureFirstLaunch();
        appContext.detach();
        snooze(2);
        App.launch();
    }
}

Given("the app is launched for the first time", function(scenarioContext) {
    Utils.renameRcFile();
    test.log("Launch app");
    App.launch();
    test.verify(App.windowVisible(30000), "Linphone main window appeared");
});

Step("the welcome page is visible", function(scenarioContext) {
    ensureWelcomePageDisplay();
    test.verify(WelcomePage.isVisible(10000), "Linphone welcome page is visible");
});

When("the user navigates through the welcome page carousel",
     function(scenarioContext) { WelcomePage.navigateThroughCarousel(); });

When("the user skips the welcome page", function(scenarioContext) { WelcomePage.skipIfPresent(); });

Then(
    "the user is redirected to the login page",
    function(scenarioContext) { test.verify(LoginPage.isVisible(10000), "Login page is visible") });