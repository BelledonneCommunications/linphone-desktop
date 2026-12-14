import * as L from "squishlib.js";
import {tr} from "translate.js";

export var LoginPage = {
    isVisible : function(t) { return L.waitForNamed("loginPage", t);},
    openThirdPartySipAccount : function() {
        L.click(tr("LoginPage", "assistant_login_third_party_sip_account_title"), 20000);
    },
    enterCredentials : function(username, password) {
        type(L.waitForNamed("usernameEdit", 5000), username);
        type(L.waitForNamed("passwordEdit", 5000), password);
    },
    signIn : function() { L.clickNamed("connectionButton", 2000);},
    canSignIn : function() {
        var button = L.waitForNamed("connectionButton", 5000);
        return button != null && button.enabled;
    },
    signInFailed : function() {
        var errorText = L.waitForNamed("errorText", 5000);
        return errorText != null && errorText.length != 0;
    }
};
