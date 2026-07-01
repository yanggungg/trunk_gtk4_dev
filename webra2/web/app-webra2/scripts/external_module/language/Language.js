
let languageData = null

export const setLanguageData = ( pramLang ) => {
  let result  = true
  if( typeof( pramLang ) == "object" ){
    for( const key of Object.keys( pramLang ) ){
      if( typeof( pramLang[key] ) !== "string" ) {
        result = false
        break
      }
    }
  }

  if( result ){
    languageData = pramLang
  }else{
    throw new Error("paramLang is not languageData format!")
  }
  
}

export const lang = ( key ) => {
  if( languageData == null ){
    throw new Error("No setting Langauge data!")
  }

  return languageData[key] ? languageData[key] : key 
}