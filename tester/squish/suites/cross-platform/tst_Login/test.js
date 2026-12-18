import {App} from "app.js";
import {LoginPage} from "loginPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import {SipLoginPage} from "sipLoginPage.js";
import {Utils} from "utils.js";
import {WelcomePage} from "welcomePage.js";

function main() {
    test.log("env forced language " + OS.getenv("LINPHONE_FORCE_LANGUAGE"));
    App.launchInstance("login");
    WelcomePage.skipIfPresent();
    var account = provisionedAccount();
    test.log("login as " + account.identity);
    LoginPage.openThirdPartySipAccount();
    SipLoginPage.acknowledgeWarning();
    SipLoginPage.login(account);

    test.verify(MainPage.waitLoaded(), "Logged in: main navigation visible");
}
