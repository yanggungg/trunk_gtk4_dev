var gArgCountErr = 'The "%%" function requires an even number of arguments.\nArguments should be in the form "atttributeName", "attributeValue", ...';
var gTagAttrs = null;
var gQTGeneratorVersion = 1.2;
var gQTBehaviorID = "qt_event_source";
var gQTEventsEnabled = false;

function AC_QuickTimeVersion() {
    return gQTGeneratorVersion
}

function _QTComplain(A, B) {
    B = B.replace("%%", A);
    alert(B)
}

function _QTIsMSIE() {
    var A = navigator.userAgent.toLowerCase();
    var B = /msie/.test(A) && !/opera/.test(A);
    return B
}

function _QTGenerateBehavior() {
    return objTag = '<!--[if IE]><object id="' + gQTBehaviorID + '" classid="clsid:CB927D12-4FF7-4a9e-A169-56E4B8A75598"></object><![endif]-->'
}

function _QTPageHasBehaviorObject(E, A) {
    var B = false;
    var C = document.getElementsByTagName("object");
    for (var F = 0, D; D = C[F]; F++) {
        if (D.getAttribute("classid") == "clsid:CB927D12-4FF7-4a9e-A169-56E4B8A75598") {
            if (D.getAttribute("id") == gQTBehaviorID) {
                B = true
            }
            break
        }
    }
    return B
}

function _QTShouldInsertBehavior() {
    var A = false;
    if (gQTEventsEnabled && _QTIsMSIE() && !_QTPageHasBehaviorObject()) {
        A = true
    }
    return A
}

function _QTAddAttribute(C, D, A) {
    var B;
    B = gTagAttrs[C + D];
    if (null == B) {
        B = gTagAttrs[D]
    }
    if (null != B) {
        if (0 == D.indexOf(C) && (null == A)) {
            A = D.substring(C.length)
        }
        if (null == A) {
            A = D
        }
        return " " + A + '="' + B + '"'
    } else {
        return ""
    }
}

function _QTAddObjectAttr(B, A) {
    if (0 == B.indexOf("emb#")) {
        return ""
    }
    if (0 == B.indexOf("obj#") && (null == A)) {
        A = B.substring(4)
    }
    return _QTAddAttribute("obj#", B, A)
}

function _QTAddEmbedAttr(B, A) {
    if (0 == B.indexOf("obj#")) {
        return ""
    }
    if (0 == B.indexOf("emb#") && (null == A)) {
        A = B.substring(4)
    }
    return _QTAddAttribute("emb#", B, A)
}

function _QTAddObjectParam(E, C) {
    var D;
    var B = "";
    var A = (C) ? " />" : ">";
    if (-1 == E.indexOf("emb#")) {
        D = gTagAttrs["obj#" + E];
        if (null == D) {
            D = gTagAttrs[E]
        }
        if (0 == E.indexOf("obj#")) {
            E = E.substring(4)
        }
        if (null != D) {
            B = '<param name="' + E + '" value="' + D + '"' + A
        }
    }
    return B
}

function _QTDeleteTagAttrs() {
    for (var B = 0; B < arguments.length; B++) {
        var A = arguments[B];
        delete gTagAttrs[A];
        delete gTagAttrs["emb#" + A];
        delete gTagAttrs["obj#" + A]
    }
}

function _QTGenerate(G, H, B) {
    if (B.length < 4 || (0 != (B.length % 2))) {
        _QTComplain(G, gArgCountErr);
        return ""
    }
    gTagAttrs = new Object();
    gTagAttrs.src = B[0];
    gTagAttrs.width = B[1];
    gTagAttrs.height = B[2];
   
    gTagAttrs.classid = "clsid:02BF25D5-8C17-4B23-BC80-D3488ABDDC6B";  
    
    
    gTagAttrs.pluginspage = "http://www.apple.com/quicktime/download/";
    var F = B[3];
    if ((null == F) || ("" == F)) {
        F = "7,3,0,0"
    }
    gTagAttrs.codebase = "http://www.apple.com/qtactivex/qtplugin.cab#version=" + F;
    var C, A;
    for (var E = 4; E < B.length; E += 2) {
        C = B[E].toLowerCase();
        A = B[E + 1];
        gTagAttrs[C] = A;
        if (("postdomevents" == C) && (A.toLowerCase() != "false")) {
            gQTEventsEnabled = true;
            if (_QTIsMSIE()) {
                gTagAttrs["obj#style"] = "behavior:url(#" + gQTBehaviorID + ")"
            }
        }
    }
    var D = "<object " + _QTAddObjectAttr("classid") + _QTAddObjectAttr("width") + _QTAddObjectAttr("height") + _QTAddObjectAttr("codebase") + _QTAddObjectAttr("name") + _QTAddObjectAttr("id") + _QTAddObjectAttr("tabindex") + _QTAddObjectAttr("hspace") + _QTAddObjectAttr("vspace") + _QTAddObjectAttr("border") + _QTAddObjectAttr("align") + _QTAddObjectAttr("class") + _QTAddObjectAttr("title") + _QTAddObjectAttr("accesskey") + _QTAddObjectAttr("noexternaldata") + _QTAddObjectAttr("obj#style") + ">" + _QTAddObjectParam("src", H);
    var I = "<embed " + _QTAddEmbedAttr("src") + _QTAddEmbedAttr("width") + _QTAddEmbedAttr("height") + _QTAddEmbedAttr("pluginspage") + _QTAddEmbedAttr("name") + _QTAddEmbedAttr("id") + _QTAddEmbedAttr("align") + _QTAddEmbedAttr("tabindex");
    _QTDeleteTagAttrs("src", "width", "height", "pluginspage", "classid", "codebase", "name", "tabindex", "hspace", "vspace", "border", "align", "noexternaldata", "class", "title", "accesskey", "id", "style");
    for (var C in gTagAttrs) {
        A = gTagAttrs[C];
        if (null != A) {
            I += _QTAddEmbedAttr(C);
            D += _QTAddObjectParam(C, H)
        }
    }
    return D + I + "></embed></object>"
}

function QT_GenerateOBJECTText() {
    var A = _QTGenerate("QT_GenerateOBJECTText", false, arguments);
    if (_QTShouldInsertBehavior()) {
        A = _QTGenerateBehavior() + A
    }
    return A
}

function QT_GenerateOBJECTText_XHTML() {
    var A = _QTGenerate("QT_GenerateOBJECTText_XHTML", true, arguments);
    if (_QTShouldInsertBehavior()) {
        A = _QTGenerateBehavior() + A
    }
    return A
}

function QT_WriteOBJECT(arguments) {
    var A = _QTGenerate("QT_WriteOBJECT", false, arguments);
    if (_QTShouldInsertBehavior() && 0) {
        document.writeln(_QTGenerateBehavior())
    }
    // alert(A);
    // document.getElementById('activeX').innerHTML = A;
    // writeln(A)
    return A;
}

function QT_WriteOBJECT_XHTML() {
    var A = _QTGenerate("QT_WriteOBJECT_XHTML", true, arguments);
    if (_QTShouldInsertBehavior()) {
        document.writeln(_QTGenerateBehavior())
    }
    document.writeln(A)
}

function QT_GenerateBehaviorOBJECT() {
    return _QTGenerateBehavior()
}

function QT_ReplaceElementContents() {
    var C = arguments[0];
    var B = [];
    for (var A = 1; A < arguments.length; A++) {
        B.push(arguments[A])
    }
    var D = _QTGenerate("QT_ReplaceElementContents", false, B);
    if (D.length > 0) {
        C.innerHTML = D
    }
}

function QT_ReplaceElementContents_XHTML() {
    var C = arguments[0];
    var B = [];
    for (var A = 1; A < arguments.length; A++) {
        B.push(arguments[A])
    }
    var D = _QTGenerate("QT_ReplaceElementContents_XHTML", true, B);
    if (D.length > 0) {
        C.innerHTML = D
    }
};


var detectableWithVB=false;
var pluginFound=false;
var javascriptVersion1_1=window.location.replace!=undefined;
function goURL(A){if(javascriptVersion1_1){window.location.replace(A)}else{window.location=A}return }function redirectCheck(C,B,A){if(B&&((C&&A)||(!C&&!A))){goURL(B);return C}else{return C}}function canDetectPlugins(){if(detectableWithVB||(navigator.plugins&&navigator.plugins.length>0)){return true}else{return false}}
function detectPelcoMediaPlayer(A,B){
    
    try {
      new ActiveXObject("PELCOMEDIAPLAYER.PelcoMediaPlayerCtrl.1");
      return true;
      // console.log("pluginFound");
    }
    catch (ex) {
      console.log("PMP Not found");
      return false;
      
    }
    pluginFound=detectPlugin("Pelco Media Player");
    if(!pluginFound&&detectableWithVB)
    {
        pluginFound=detectActiveXControl("PELCOMEDIAPLAYER.PelcoMediaPlayerCtrl.1");
    }
return redirectCheck(pluginFound,A,B)
}
function detectFlash(A,B){pluginFound=detectPlugin("Shockwave","Flash");if(!pluginFound&&detectableWithVB){pluginFound=detectActiveXControl("ShockwaveFlash.ShockwaveFlash.1")}return redirectCheck(pluginFound,A,B)}function detectDirector(A,B){pluginFound=detectPlugin("Shockwave","Director");if(!pluginFound&&detectableWithVB){pluginFound=detectActiveXControl("SWCtl.SWCtl.1")}return redirectCheck(pluginFound,A,B)}function detectQuickTime(A,B){pluginFound=detectPlugin("QuickTime");if(!pluginFound&&detectableWithVB){pluginFound=detectQuickTimeActiveXControl()}return redirectCheck(pluginFound,A,B)}function detectReal(A,B){pluginFound=detectPlugin("RealPlayer");if(!pluginFound&&detectableWithVB){pluginFound=(detectActiveXControl("rmocx.RealPlayer G2 Control")||detectActiveXControl("RealPlayer.RealPlayer(tm) ActiveX Control (32-bit)")||detectActiveXControl("RealVideo.RealVideo(tm) ActiveX Control (32-bit)"))}return redirectCheck(pluginFound,A,B)}function detectWindowsMedia(A,B){pluginFound=detectPlugin("Windows Media");if(!pluginFound&&detectableWithVB){pluginFound=detectActiveXControl("MediaPlayer.MediaPlayer.1")}return redirectCheck(pluginFound,A,B)}
function detectPlugin(){
    var B=detectPlugin.arguments;
    // console.log(B);
    var A=false;
    console.log(navigator.plugins);
    if(navigator.plugins&&navigator.plugins.length>0)
    {
        var D=navigator.plugins.length;

        for(pluginsArrayCounter=0;pluginsArrayCounter<D;pluginsArrayCounter++)
        {
            var C=0;
            for(namesCounter=0;namesCounter<B.length;namesCounter++)
            {
                if((navigator.plugins[pluginsArrayCounter].name.indexOf(B[namesCounter])>=0)||(navigator.plugins[pluginsArrayCounter].description.indexOf(B[namesCounter])>=0))
                {
                    C++
                }
            }
            if(C==B.length)
            {
                A=true;
                break;
            }
        }
    }
    return A}
    if((navigator.userAgent.indexOf("MSIE")!=-1)&&(navigator.userAgent.indexOf("Win")!=-1)){document.writeln('<script language="VBscript">');document.writeln("'do a one-time test for a version of VBScript that can handle this code");document.writeln("detectableWithVB = False");document.writeln("If ScriptEngineMajorVersion >= 2 then");document.writeln("  detectableWithVB = True");document.writeln("End If");document.writeln("'this next function will detect most plugins");document.writeln("Function detectActiveXControl(activeXControlName)");document.writeln("  on error resume next");document.writeln("  detectActiveXControl = False");document.writeln("  If detectableWithVB Then");document.writeln("     detectActiveXControl = IsObject(CreateObject(activeXControlName))");document.writeln("  End If");document.writeln("End Function");document.writeln("'and the following function handles QuickTime");document.writeln("Function detectQuickTimeActiveXControl()");document.writeln("  on error resume next");document.writeln("  detectQuickTimeActiveXControl = False");document.writeln("  If detectableWithVB Then");document.writeln("    detectQuickTimeActiveXControl = False");document.writeln("    hasQuickTimeChecker = false");document.writeln('    Set hasQuickTimeChecker = CreateObject("QuickTimeCheckObject.QuickTimeCheck.1")');document.writeln("    If IsObject(hasQuickTimeChecker) Then");document.writeln("      If hasQuickTimeChecker.IsQuickTimeAvailable(0) Then ");document.writeln("        detectQuickTimeActiveXControl = True");document.writeln("      End If");document.writeln("    End If");document.writeln("  End If");document.writeln("End Function");document.writeln("<\/script>")};