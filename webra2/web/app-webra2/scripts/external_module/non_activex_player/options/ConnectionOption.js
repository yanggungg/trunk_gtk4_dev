
export default class ConnectionOption{
  addr
  httpPort
  rtspPort
  userId
  userPwd

  constructor( 
    addr = window.location.hostname,
    httpPort = 8080,
    rtspPort = 5554,
    userId = "User",
    userPwd = "UserPassword",
    isItxRtsp = false
  ){
    this.addr = addr
    this.httpPort = httpPort
    this.rtspPort = rtspPort
    this.userId = userId
    this.userPwd = userPwd
    this.isItxRtsp = isItxRtsp
  }

}