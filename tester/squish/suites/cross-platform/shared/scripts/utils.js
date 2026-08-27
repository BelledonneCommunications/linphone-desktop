export var Utils = {
    window: function(t){
        var end=Date.now()+(t||30000);
        do{ var r=findAllObjects({"type":"QQuickApplicationWindow"}); if(r&&r.length)return r[0]; snooze(0.5); }while(Date.now()<end);
        return null;
    },
    detectOS: function()
    {
        if (os.getenv("WINDIR") || os.getenv("windir")) {
            return "Windows";
        } else if (os.exists("/System/Library/CoreServices")) {
            return "MacOS";
        } else {
            return "Linux";
        }
    },
    deleteRcFile: function(){
        test.log("Delete rc file for OS " + OS.name);
        var chemins = {
            "windows": "C:\\Users\\" + OS.getenv("USERNAME") + "\\AppData\\Local\\linphone\\linphonerc",
            "linux":   OS.getenv("HOME") + "/.config/linphone/linphonerc",
            "darwin":   OS.getenv("HOME") + "/Library/Preferences/linphone/linphonerc"
        };

        var chemin = chemins[OS.name.toLowerCase()];

        if (!chemin) {
            test.warning("OS non reconnu : " + OS.name.toLowerCase());
            return;
        }

        if (File.exists(chemin)) {
            File.remove(chemin);
            test.log("Fichier supprimé : " + chemin);
        } else {
            test.log("Rien à supprimer, fichier absent : " + chemin);
        }
    }
}
