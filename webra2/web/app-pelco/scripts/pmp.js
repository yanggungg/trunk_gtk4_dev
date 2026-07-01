var gTagAttrs = null;
// did not update to 1.7.0 yet: since nothing on the camera actually requires 1.7.0 to be installed
function PluginVersion() { return 1.0; }
var DEFAULT_PMP_VERSION = "1,0,0,0";

function _PMPAddObjectAttr(name)
{
    var value = gTagAttrs[name];
    if (value == null) return "";
    return ' ' + name + '="' + value + '"';
}

function _PMPAddObjectParam(name, generateXHTML) {
    // ignore certain QT tags
    if ((name == "ENABLEJAVASCRIPT") || /*(name == "AUTOPLAY") ||*/ (name == "SCALE") ||
        /*(name == "CONTROLLER") ||*/ (name == "TYPE") || (name == "POSTDOMEVENTS") ||
        (name == "SHOWLOGO")) {
        return "";
    }

    var paramValue = gTagAttrs[name];
    if (paramValue == null) return "";
    var endTagChar = (generateXHTML) ? '/>' : '>';

    if (name == "qtsrc") name = "RTSPURL";    
    return '<param name="' + name + '" value="' + paramValue + '"' + endTagChar;
}

function _PMPDeleteTagAttrs() {
    for (var i = 0; i < arguments.length; i++) {
        var attrName = arguments[i];
        delete gTagAttrs[attrName];
    }
}

function _PMPGenerate(callingFuncName, generateXHTML, args)
{
    if ((args.length < 4) || ((args.length % 2) != 0)) {
        alert("PMP:" + callingFuncName + " - number of arguments error");
        return "";
    }

    gTagAttrs = new Object();
    gTagAttrs["src"] = args[0];
    gTagAttrs["width"] = args[1];
    gTagAttrs["height"] = args[2];
    //gTagAttrs["classid"] = "CLSID:6D8EB00F-C5C8-45B9-9217-2CFAD8D930AC";
    gTagAttrs["classid"] = "CLSID:7C6BC944-B84C-494D-BDA1-94EFBE2606B5";
    gTagAttrs["id"] = args[6];
    
    gTagAttrs["pluginspage"] = "";

    var activexVers = args[3];
    if ((activexVers == null) || (activexVers == "")) {
        activexVers = DEFAULT_PMP_VERSION;
    }
    //gTagAttrs["codebase"] = "http://www.pelco.com/downloads/PelcoMediaPlayer.CAB#version=" + activexVers;

    var attrName, attrValue;
    for (var i = 4; i < args.length; i += 2) {
        attrName = args[i].toLowerCase();
        attrValue = args[i + 1];
        gTagAttrs[attrName] = attrValue;
    }

    var objTag = '<OBJECT '
                            + _PMPAddObjectAttr("classid")
                            + _PMPAddObjectAttr("width")
                            + _PMPAddObjectAttr("height")
    //+ _PMPAddObjectAttr("codebase")
                            + _PMPAddObjectAttr("name")
                            + _PMPAddObjectAttr("id")
                            + _PMPAddObjectAttr("tabindex")
                            + _PMPAddObjectAttr("hspace")
                            + _PMPAddObjectAttr("vspace")
                            + _PMPAddObjectAttr("border")
                            + _PMPAddObjectAttr("align")
                            + '>'
                            + _PMPAddObjectParam("qtsrc", generateXHTML);

    // delete the required attribute and add any optional ones
    _PMPDeleteTagAttrs("classid", "width", "height", "codebase", "name", "id", 
                        "tabindex", "hspace", "vspace", "border", "align", "src", "qtsrc", "pluginspage");
    for (var attrName in gTagAttrs) {
        objTag += _PMPAddObjectParam(attrName, generateXHTML);
    }

    //end OBJECT tag
    return objTag + '</OB' + 'JECT' + '>';   
}

function GenerateOBJECTText() 
{
    return _PMPGenerate("GenerateOBJECTText", false, arguments);     
}

function GenerateOBJECTText_XHTML()
{
    return _PMPGenerate("GenerateOBJECTText_XHTML", true, arguments);
}

function WriteOBJECT() {

}

function WriteOBJECT_XHTML() {
}

function GenerateBehaviorOBJECT() {
}

function ReplaceElementContents() {
}

function ReplaceElementContents_XHTML() {
}


