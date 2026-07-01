export default class AiMetaModel {
  ch = -1
  
  // process_time = 0
  // source = ""
  // timestamp = 0
  // topic = ""
  // annotationList = []

  // trackId = 0
  // ruleId = 0
  // direction = ""
  event = {}

  constructor(ch) {
    this.ch = ch
  }

  getElementByString = (elementString) => {
    let pre = window.document.createElement('pre')
    pre.innerHTML = elementString
    return pre.querySelector('*')
  }

  parseAIXML(rawData) {
      var xmlParser = new DOMParser();
      
      var xmlDoc = xmlParser.parseFromString( rawData, "text/xml");

      // console.log(rawData);

      for (var i = 0; i != xmlDoc.getElementsByTagName('tt:SimpleItem').length; i++) {
        var elem = xmlDoc.getElementsByTagName('tt:SimpleItem')[i];
        if (elem.getAttribute('Name') != null && elem.getAttribute('Name') == 'Base64JSON') {
          this.parseAIJson(xmlDoc.getElementsByTagName('tt:SimpleItem')[i].getAttribute('Value'));
        }
      }

      return;
  }

  parseAIJson(base64Data) {
    const jsonData = atob(base64Data);
    // aiMetaData = JSON.parse(jsonData);
    const obj = JSON.parse(jsonData);
    this.event = obj
    // console.log("aiMetaData: " + aiMetaData);
    // console.log("[hing] topic : " + obj.topic);

    // switch(obj.topic) {
    //   case "Analytics/FieldDetector/ObjectDetected":
    //     this.process_time = obj.process_time;
    //     this.source = obj.source;
    //     this.timestamp = obj.timestamp;
    //     this.topic = obj.topic;

    //     for (var i = 0; i < obj.metadata.annotations.length; i++) {
    //       this._makeAnnotation(
    //         obj.metadata.annotations[i].track_id,
    //         obj.metadata.annotations[i].class,
    //         obj.metadata.annotations[i].score,
    //         null,
    //         null,
    //         obj.metadata.annotations[i].bbox)
    //     }
    //     break;

    //   case "RuleEngine/LineDetector/Crossed":
    //     console.log("[hing] Crossed : " + jsonData);
    //     this.source = obj.source;
    //     this.timestamp = obj.timestamp;
    //     this.topic = obj.topic;

    //     for (var i = 0; i < obj.metadata.annotations.length; i++) {
    //       this._makeAnnotation(
    //         obj.metadata.annotations[i].track_id,
    //         obj.metadata.annotations[i].class,
    //         obj.metadata.annotations[i].score,
    //         obj.metadata.annotations[i].rule_id,
    //         obj.metadata.annotations[i].direction,
    //         obj.metadata.annotations[i].bbox)
    //     }
    //     break;

    //   case "RuleEngine/FieldDetector/ObjectsInside":
    //     console.log("[hing] ObjectsInside : " + jsonData);
    //     break;

    //   case "RuleEngine/LoiteringDetector/ObjectIsStopped": 
    //     console.log("[hing] ObjectIsStopped : " + jsonData);
    //     break;

    //   case "RuleEngine/LoiteringDetector/ObjectIsRemoved":
    //     console.log("[hing] ObjectIsRemoved : " + jsonData);
    //     break;

    //   case "RuleEngine/LoiteringDetector/ObjectIsLoitering":
    //     console.log("[hing] ObjectIsLoitering : " + jsonData); 
    //     break;

    //   case "RuleEngine/CountAggregation/CounterEvent":
    //     console.log("[hing] CounterEvent : " + jsonData);
    //     this.source = obj.source;
    //     this.timestamp = obj.timestamp;
    //     this.topic = obj.topic;

    //     for (var i = 0; i < obj.metadata.annotations.length; i++) {
    //       this._makeAnnotation(
    //         obj.metadata.annotations[i].track_id,
    //         obj.metadata.annotations[i].class,
    //         obj.metadata.annotations[i].score,
    //         obj.metadata.annotations[i].rule_id,
    //         obj.metadata.annotations[i].direction,
    //         obj.metadata.annotations[i].bbox)
    //     }
    //     break;
          
    //   case "RuleEngine/CountAggregation/Counter":
    //     console.log("[hing] Counter : " + jsonData);
    //     break;

    //   case "RuleEngine/FieldDetector/IntrusionDetection":
    //     console.log("[hing] IntrusionDetection : " + jsonData); 
    //     break;

    //   case "RuleEngine/FieldDetector/IllegalParking":
    //     console.log("[hing] IllegalParking : " + jsonData);
    //     break;

    //   default:
    //     break;
    // }

  }

  _makeAnnotation(trackId, classId, score, ruleId, direction, bbox) {
    const annotation = new AnnotationEntry(trackId, classId, score, ruleId, direction, bbox)
    this.annotationList.push(annotation)
  }
}

class AnnotationEntry {
  // constructor(bbox, classId, score, trackId) {
  //   this.bbox = bbox
  //   this.class = classId
  //   this.score = score
  //   this.track_id = trackId
  // }
  constructor(trackId, classId, score, ruleId, direction, bbox) {
    this.trackId = trackId
    this.class = classId
    this.score = score
    this.ruleId = ruleId
    this.direction = direction
    this.bbox = bbox
  }
}


