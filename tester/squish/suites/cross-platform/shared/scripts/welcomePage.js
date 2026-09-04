import * as L from "squishlib.js";
import {tr} from "translate.js";

export var WelcomePage = {
    isVisible : function(t) { return L.waitForNamed("welcomePage", t);},
    navigateThroughCarousel : function() {
        if (L.clickIfVisible(tr("WelcomePage", "next"), 15000))
            snooze(1);
        if (L.clickIfVisible(tr("WelcomePage", "next"), 15000))
            snooze(1);
        if (L.clickIfVisible(tr("WelcomePage", "start"), 15000))
            snooze(1);
    },
    skipIfPresent : function() {
        if (L.clickIfVisible(tr("WelcomePage", "welcome_carousel_skip"), 15000))
            snooze(1);
    }
};
