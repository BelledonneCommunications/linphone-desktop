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
    if (!ContactsPage.creationPageVisible())
        ContactsPage.openCreationPage();
    test.verify(ContactsPage.creationPageVisible(), "Contact creation form is visible");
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
        var contains = ContactsPage.listContainsContact(value);
        test.verify(contains, "List contains contact");
        break;
    default:
        test.fail("Unknown value: " + value);
    }
});

When("the user saves the contact without any naming information", function(context) {
    var contactList = L.waitForNamed("contactList", 3000);
    if (!contactList) {
        test.fail("Could not retreive contacts count");
    }
    context.userData["contactsCount"] = contactList.count;
    test.log("contacts count = " + contactList.count);
    ContactsPage.saveContact();
    context.userData["noNameMessageFound"] = waitFor(function() {
        var nameField = L.waitForNamed("contactEditionGivenNameLayout", 1000);
        var errorMsg = nameField.errorMessage;
        test.log("error message is " + errorMsg);
        return (errorMsg ==
                    tr("contact_editor_mandatory_first_name_last_name_or_company_not_filled"),
                "Name error message displayed");
    }, 5000);
});

Then("the user is informed that the contact needs a name", function(context) {
    var found = context.userData["noNameMessageFound"];
    test.verify(found, "Error message appeared");
});

Step("the contact is not created", function(context) {
    var contactList = L.waitForNamed("contactList", 3000);
    if (!contactList) {
        test.fail("Could not retreive contacts count");
    }
    var oldCount = context.userData["contactsCount"];
    var newCount = contactList.count;
    test.verify(oldCount == newCount, "Empty contact was not added to contact list");
});

When("the user sets the contact name to \"Benoit Durand\"", function(context) {
    var name = "Benoit Durand";
    ContactsPage.setContactFirstName(name);
    context.userData["benoitName"] = name;
});

Step("the user saves the contact without any SIP address or phone number",
     function(context) { ContactsPage.saveContact(); });

Then("the contact \"Benoit Durand\" is part of the user address book", function(context) {
    var name = context.userData["benoitName"];
    test.log("try to find name in contacts " + name);
    test.verify(ContactsPage.listContainsContact(name));
});

Step("the user adds the invalid SIP address \"sip:alice@@example.fr\" to the contact",
     function() { ContactsPage.setContactAddress("sip:alice@@example.fr"); });

Then("the user is informed that the address is invalid", function() {

});
