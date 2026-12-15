import {App} from "app.js";
import {CallWindow} from "callWindow.js";
import {ContactsPage} from "contactsPage.js";
import {DialerPage} from "dialerPage.js";
import {MainPage} from "mainPage.js";
import {provisionedAccount} from "serverAccount.js";
import * as L from "squishlib.js";
import {tr} from "translate.js";
import {WelcomePage} from "welcomePage.js";

import {CallPage} from "../../shared/scripts/callPage.js";

Given("the user is creating a new contact", function(context) {
    if (!App.windowVisible())
        App.launchInstance("test");
    WelcomePage.skipIfPresent();
    ContactsPage.open();
    ContactsPage.openCreationPage();
    ContactsPage.creationPageVisible();
});

When("the user sets the contact name to \"Alice Dupont\"", function(context) {
    ContactsPage.setContactFirstName("Alice Dupont");
    context.userData["contactName"] = "Alice Dupont";
});

Step("the user adds the SIP address \"sip:alice@example.org\" to the contact", function(context) {
    ContactsPage.setContactAddress("sip:alice@example.org");
    context.userData["contactAddress"] = "sip:alice@example.org";
});

Step("the user saves the contact", function(context) { ContactsPage.saveContact(); });

Then("the contact \"Alice Dupont\" is part of the user address book", function(context) {
    var address = context.userData["contactAddress"];
    test.log("try to find address in contacts " + address);
    test.verify(ContactsPage.listContainsContact(address));
});

When("the user sets only the \"|any|\" to \"|any|\"", function(context, field, value) {
    switch (field) {
    case "first name":
        ContactsPage.setContactFirstName(value);
        break;
    case "last name":
        ContactsPage.setContactLastName(value);
        break;
    case "organisation":
        ContactsPage.setContactOrganization(value);
        break;
    default:
        test.fail("Unknown field: " + field);
    }
});

Then("the contact \"|word|\" is part of the user address book", function(context, value) {
    switch (value) {
    case "Alice":
    case "Dupont":
    case "ACME":
        var contains = CallPage.listContainsContact(value);
        test.verify(contains, "List contains contact");
        break;
    default:
        test.fail("Unknown value: " + value);
    }
});

When("the user saves the contact without any naming information",
     function(context) { ContactsPage.saveContact(); });

Then("the user is informed that the contact needs a name", function(context) {

});
