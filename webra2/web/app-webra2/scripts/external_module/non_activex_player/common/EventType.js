
let unique = 0

export const EVENT_TYPE = {
  PLAY_CTRL: {
    PREPARE : unique++,
    FIRST_FRAME_RECEIVED : unique++,
    DECODED_FRAME_SEND : unique++,
    INIT_DONE : unique++,
    READY_DONE : unique++,
    TERMINATE_DONE : unique++,
    INIT_RTP_TIME : unique++
  },
  VIDEO_CLICK : unique++,
  VIDEO_DBCLICK : unique++,
  MOUSE_EVENT : {
    ZOOM : unique++,
    CLICK : unique++,
    DBCLICK : unique++,
    MOUSEDOWN: unique++,
    MOUSEMOVE: unique++,
    MOUSEUP: unique++,
    MOUSEOUT: unique++
  }
}
