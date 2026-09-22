export var Utils = {
    window : function(t) {
        var end = Date.now() + (t || 30000);
        do {
            var r = findAllObjects({"type" : "QQuickApplicationWindow"});
            if (r && r.length)
                return r[0];
            snooze(0.5);
        } while (Date.now() < end);
        return null;
    },
    detectOS : function() {
        if (os.getenv("WINDIR") || os.getenv("windir")) {
            return "Windows";
        } else if (os.exists("/System/Library/CoreServices")) {
            return "MacOS";
        } else {
            return "Linux";
        }
    },
    deleteRcFile : function() {
        test.log("Delete rc file for OS " + OS.name);
        var paths = {
            "windows" :
                "C:\\Users\\" + OS.getenv("USERNAME") + "\\AppData\\Local\\linphone\\linphonerc",
            "linux" : OS.getenv("HOME") + "/.config/linphone/linphonerc",
            "darwin" : OS.getenv("HOME") + "/Library/Preferences/linphone/linphonerc"
        };

        var path = paths[OS.name.toLowerCase()];

        if (!path) {
            test.warning("OS non reconnu : " + OS.name.toLowerCase());
            return;
        }

        if (File.exists(path)) {
            File.remove(path);
            test.log("File deleted : " + path);
        } else {
            test.log("Nothing to delete, file does not exist : " + path);
        }
    },
    renameRcFile : function() {
        test.log("Rename rc file for OS " + OS.name);
        var paths = {
            "windows" :
                "C:\\Users\\" + OS.getenv("USERNAME") + "\\AppData\\Local\\linphone\\linphonerc",
            "linux" : OS.getenv("HOME") + "/.config/linphone/linphonerc",
            "darwin" : OS.getenv("HOME") + "/Library/Preferences/linphone/linphonerc"
        };

        var path = paths[OS.name.toLowerCase()];

        if (!path) {
            test.warning("OS not defined : " + OS.name.toLowerCase());
            return;
        }

        if (File.exists(path)) {
            var newPath = path + "backup";
            if (!File.exists(newPath)) {
                File.copy(path, newPath);
            }
            File.remove(path);
            test.log("File renamed : " + newPath);
        } else {
            test.log("Nothing to rename, file does not exist : " + path);
        }
    },
    renameConfFile : function() {
        test.log("Rename rc file for OS " + OS.name);
        var paths = {
            "windows" :
                "C:\\Users\\" + OS.getenv("USERNAME") + "\\AppData\\Local\\linphone\\linphone.conf",
            "linux" : OS.getenv("HOME") + "/.config/linphone/linphone.conf",
            "darwin" : OS.getenv("HOME") + "/Library/Preferences/linphone/linphone.conf"
        };

        var path = paths[OS.name.toLowerCase()];

        if (!path) {
            test.warning("OS not defined : " + OS.name.toLowerCase());
            return;
        }

        if (File.exists(path)) {
            var newPath = path + "backup";
            File.remove(newPath);
            File.copy(path, newPath);
            File.remove(path);
            test.log("File renamed : " + newPath);
        } else {
            test.log("Nothing to rename, file does not exist : " + path);
        }
    }
}
