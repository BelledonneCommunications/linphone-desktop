import * as L from "squishlib.js";

export var MainPage = {
    waitLoaded : function(t) { return L.hasType(/TabButton/, t || 9000);},
    isVisible : function(t) { return L.waitForNamed("mainStackLayout", t);}
};
