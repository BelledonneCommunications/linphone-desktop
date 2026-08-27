import { App } from "app.js";
import { Utils } from "utils.js";
import { WelcomePage } from "welcomePage.js";
import { LoginPage } from "loginPage.js";
import { SipLoginPage } from "sipLoginPage.js";
import { MainPage } from "mainPage.js";
import { provisionedAccount } from "serverAccount.js";

function main(){
    Utils.deleteRcFile();
    test.log("env forced language " + OS.getenv("LINPHONE_FORCE_LANGUAGE"));
    App.launch();
    WelcomePage.skipIfPresent();
    var account = provisionedAccount();
    test.log("login as "+account.identity);
    LoginPage.openThirdPartySipAccount();
    SipLoginPage.acknowledgeWarning();
    SipLoginPage.login(account);

    test.verify(MainPage.waitLoaded(), "Logged in: main navigation visible");
}
