import * as L from "squishlib.js";

export var MainPage = {
    waitLoaded : function(t) { return L.hasType(/TabButton/, t || 90000);},
    isVisible : function(t) { return L.waitForNamed("mainStackLayout", t);},
    displayContactPage : function() {
        var tabbar = L.waitForNamed("verticalTabBar", 3000);
        tabbar.currentIndex = 1;
        // L.clickNamed("contactTabButton", 2000);
    },
    displayCallPage : function() {
        var tabbar = L.waitForNamed("verticalTabBar", 3000);
        if (!tabbar)
            test.fatal("Vertical tab bar not found !");
        tabbar.currentIndex = 0;
        // L.clickNamed("callTabButton", 2000);
    }
};
