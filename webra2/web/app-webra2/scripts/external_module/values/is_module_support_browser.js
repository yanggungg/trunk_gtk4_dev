
class AgentCheckOption{
  browserTypeStr         =  ""
  versionExtractRegexp   =  new RegExp()
  versionTokenSplitChar  =  null
  versionTokenIndex      =  null
  versionNumberSplitChar =  null
  pcMinVersion           =  null
  mobileMinVersion       =  null

  constructor( 
    browserTypeStr          , //"Chrome",
    versionExtractRegexp    , ///Chrome\/\d+\.\d+.\d+(.\d+)?/,
    versionTokenSplitChar   , //"/",
    versionTokenIndex       , //1,
    versionNumberSplitChar  , //".",
    pcMinVersion            , //"74",
    mobileMinVersion        , //"103"
  ){
    this.browserTypeStr         = browserTypeStr
    this.versionExtractRegexp   = versionExtractRegexp
    this.versionTokenSplitChar  = versionTokenSplitChar
    this.versionTokenIndex      = versionTokenIndex
    this.versionNumberSplitChar = versionNumberSplitChar
    this.pcMinVersion           = pcMinVersion
    this.mobileMinVersion       = mobileMinVersion
  }
}

export const agentChecker = ( opt = new AgentCheckOption() ) => {
  if( navigator.userAgent.includes( opt.browserTypeStr ) ){
    let minVersion = ""
    if( navigator.userAgent.includes( "Mobile" ) ){
      minVersion = opt.mobileMinVersion
    }else{
      minVersion = opt.pcMinVersion
    }

    let versionString = opt.versionExtractRegexp.exec( navigator.userAgent )
    if( versionString ){
      let versionNumberToken = versionString[0]
      let versionNumberTokenList = []
      let minVersionTokenList = []

      if( opt.versionNumberSplitChar ){

        if( opt.versionTokenSplitChar ){
          versionNumberToken = versionNumberToken.split( opt.versionTokenSplitChar )[ opt.versionTokenIndex ]
        }
        versionNumberTokenList = versionNumberToken.split( opt.versionNumberSplitChar )
        minVersionTokenList = minVersion.split( opt.versionNumberSplitChar )
        
      }else{
        versionNumberTokenList[0] = versionNumberToken
        minVersionTokenList[0] = minVersion
      }

      let isSame = false
      for( let i = 0; i < minVersionTokenList.length; i++ ){
        if( parseInt( versionNumberTokenList[ i ] ) > parseInt( minVersionTokenList[ i ] ) ){
          return true
        }
        isSame = ( parseInt( versionNumberTokenList[ i ] ) == parseInt( minVersionTokenList[ i ] ) )
      }
      
      if( isSame ) return true
    }
  }
  
  return false
}

// browserTypeStr , versionExtractRegexp , versionTokenSplitChar , versionTokenIndex , versionNumberSplitChar , pcMinVersion , mobileMinVersion
export const agentCheckOption = {
  chrome : new AgentCheckOption( "Chrome", /Chrome\/\d+\.\d+.\d+(.\d+)?/, "/", 1, ".", "74", "103" ),
  safari : new AgentCheckOption( "Mac OS X", /Version\/\d+\.\d+(\.\d+)?/, "/", 1, ".", "14.1", "15.5" ),
  firefox : new AgentCheckOption( "Firefox", /Firefox\/\d+\.\d/, "/", 1, ".", "90", "102" ),
}

const supportAgentCheckList = [
  agentCheckOption.chrome,
  agentCheckOption.safari,
  agentCheckOption.firefox
]

export const isModuleSupportBrowser = ( null != supportAgentCheckList.find( ( checkOption ) => { return agentChecker( checkOption ) } ) )