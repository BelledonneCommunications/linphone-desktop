#!/usr/bin/env python3
import os
import shutil
import sys

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
SPECS_ROOT = os.path.join(REPO_ROOT, "external", "feature-specs")
SUITE_ROOT = os.path.join(REPO_ROOT, "tester", "squish", "suites", "cross-platform")

BDD_TEST_CASES = {
    # "tst_BDD_CallPanelFocus": "Features/accessibility/call_panel_focus.feature",
    # "tst_BDD_ConversationListKeyboard": "Features/accessibility/conversation_list_keyboard.feature",
    # "tst_BDD_KeyboardAccess": "Features/accessibility/keyboard_access.feature",
    # "tst_BDD_WindowNavigation": "Features/accessibility/window_navigation.feature",
    # "tst_BDD_KeyboardActivation": "Features/accessibility/keyboard_activation.feature",
    # "tst_BDD_MenuFocus": "Features/accessibility/menu_focus.feature",
    "tst_BDD_Redial": "Features/call/redial.feature",
    "tst_BDD_CallHistory": "Features/call/history/call_history.feature",
    "tst_BDD_NewCall": "Features/call/new_call/new_call.feature",
    "tst_BDD_NewGroupCall": "Features/call/new_call/new_group_call.feature",
    "tst_BDD_Welcome": "Features/0_welcome/welcome.feature",
    "tst_BDD_Login": "Features/1_assistant/login.feature",
    "tst_BDD_Register": "Features/1_assistant/register.feature",
    "tst_BDD_ContactCreation": "Features/contacts/contact_creation.feature",
    "tst_BDD_ContactCreationFromExistingContext": "Features/contacts/contact_creation_from_existing_context.feature",
    "tst_BDD_ContactEdition": "Features/contacts/contact_edition.feature",
}


def main():
    for test_case, spec in sorted(BDD_TEST_CASES.items()):
        source = os.path.join(SPECS_ROOT, spec)
        if not os.path.exists(source):
            raise SystemExit(
                "missing spec %s\n"
                "The Gherkin specs live in the 'external/feature-specs' submodule; run:\n"
                "  git submodule update --init external/feature-specs" % source)
        target_dir = os.path.join(SUITE_ROOT, test_case)
        if not os.path.isdir(target_dir):
            raise SystemExit("unknown Squish test case: %s" % target_dir)
        target = os.path.join(target_dir, "test.feature")
        shutil.copyfile(source, target)
        sys.stdout.write("%s <- external/feature-specs/%s\n" % (os.path.relpath(target, REPO_ROOT), spec))


if __name__ == "__main__":
    main()
