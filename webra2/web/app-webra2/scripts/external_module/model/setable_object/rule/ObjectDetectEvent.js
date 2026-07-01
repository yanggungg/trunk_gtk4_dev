import imgPath from "../../../values/imgPath.js"

// SetableRule enable mask value
export const DETECT_EVENT_KEY = {
  DIR_POS		: "DIR_POS",		
  DIR_NEG		: "DIR_NEG",		
  ENTER			: "ENTER",			
  EXIT			: "EXIT",			
  STOPPED		: "STOPPED",		
  ABANDONED : "ABANDONED", 
  REMOVED		: "REMOVED",		
  LOITERED	: "LOITERED",	
  FALL			: "FALL",			
  COUNTER		: "COUNTER",		
  TAMPER		: "TAMPER",		
  COLOR			: "COLOR",			
  SIZE			: "SIZE",			
  CLASS			: "CLASS",			
  SPEED			: "SPEED",			
  INTRUSION : "INTRUSION", 
  FR			  : "FR",			  
  LPR			  : "LPR",			  
  GENERIC	  : "GENERIC",	  
}

export const DETECT_INTERVAL = {
  MIN : 5,
  MAX : 600
}

const aiEventImgPath = `${imgPath}/ai_event_icon`

export const DETECT_EVENT_TYPE = new Map() 
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.DIR_POS,	
  {
    mask        : 0x00000001, 
    name        : "FORWARD"  ,
    imgSrc      : `${aiEventImgPath}/live_direction_positive_n.png`, 
    useInterval : false 
  } 
)	/**< Crossed positive direction. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.DIR_NEG,	
  {
    mask        : 0x00000002, 
    name        : "REVERSE"  ,
    imgSrc      : `${aiEventImgPath}/live_direction_negative_n.png`, 
    useInterval : false 
  } 
) /**< Crossed negative direction. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.ENTER, 
  {
    mask        : 0x00000010, 
    name        : "ENTER"    ,
    imgSrc      : `${aiEventImgPath}/live_enter_n.png`, 
    useInterval : false 
  } 
) /**< Entered. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.EXIT, 
  {
    mask        : 0x00000020, 
    name        : "EXIT"     ,
    imgSrc      : `${aiEventImgPath}/live_exit_n.png`, 
    useInterval : false 
  } 
) /**< Exited. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.STOPPED,	
  {
    mask        : 0x00000040, 
    name        : "STOPPED"  ,
    imgSrc      : `${aiEventImgPath}/live_stop_n.png`, 
    useInterval : true 
  } 
) /**< Stopped. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.ABANDONED,	
  {
    mask        : 0x00000080, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}/live_abandon_n.png`, 
    useInterval : true 
  } 
) /**< Abandoned. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.REMOVED,	
  {
    mask        : 0x00000100, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}/live_remove_n.png`, 
    useInterval : false 
  } 
) /**< Removed. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.LOITERED,	
  {
    mask        : 0x00000200, 
    name        : "LOITERING",
    imgSrc      : `${aiEventImgPath}/live_loitering_n.png`, 
    useInterval : true 
  } 
) /**< Loitered. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.FALL, 
  {
    mask        : 0x00000400, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}/live_fall_n.png`, 
    useInterval : true 
  } 
) /**< Fall. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.COUNTER,	
  {
    mask        : 0x00004000, 
    name        : "COUNTER"  ,
    imgSrc      : `${aiEventImgPath}/live_count_n.png`, 
    useInterval : false 
  } 
) /**< Counter value exceeded. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.TAMPER,	
  {
    mask        : 0x00008000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}/live_temper_n.png`, 
    useInterval : false 
  } 
) /**< Camera tamper detected. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.COLOR, 
  {
    mask        : 0x00010000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}`, 
    useInterval : false 
  } 
) /**< Color filter. Not used, No Image */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.SIZE, 
  {
    mask        : 0x00020000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}`, 
    useInterval : false 
  } 
) /**< Size filter. Not used, No Image */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.CLASS, 
  {
    mask        : 0x00040000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}`, 
    useInterval : false 
  } 
) /**< Class filter. Not used, No Image */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.SPEED, 
  {
    mask        : 0x00080000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}`, 
    useInterval : false 
  } 
) /**< Speed filter. Not used, No Image */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.INTRUSION,	
  {
    mask        : 0x00100000, 
    name        : "INTRUSION",
    imgSrc      : `${aiEventImgPath}/live_intrusion_n.png`, 
    useInterval : false 
  } 
) /**< Intrusion. */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.FR,	
  {
    mask        : 0x00200000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}/live_face_n.png`, 
    useInterval : false 
  } 
) /**< Face Reco. Not used */
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.LPR, 
  {
    mask        : 0x00400000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}`, 
    useInterval : false 
  } 
) /**< LPR. Not used , No Image*/
DETECT_EVENT_TYPE.set( 
  DETECT_EVENT_KEY.GENERIC,	
  {
    mask        : 0x10000000, 
    name        : ""         ,
    imgSrc      : `${aiEventImgPath}/list_ai_n.png`, 
    useInterval : false 
  } 
) /**< Generic. AI Device Event*/



export default class ObejctDetectEvent {
  

  eventType // ObejctDetectEvent.EVENT_TYPE
  title // Multi language apply
  enable 
  interval 

  constructor( eventInfo ){
    this.eventType = eventInfo.eventType
    this.title = eventInfo.title
    this.enable = eventInfo.enable
    this.interval = eventInfo.interval
  }

}