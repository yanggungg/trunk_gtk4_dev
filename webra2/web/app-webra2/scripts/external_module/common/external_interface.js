import { isModuleSupportBrowser } from "../values/is_module_support_browser.js"

window.webraExternalModule = {
  isModuleSupportBrowser : isModuleSupportBrowser
}

export const addExternalModuleInterface = ( supportFeatureObject = {} ) => {
  Object.keys( supportFeatureObject ).forEach( ( featureName ) => {
    if( isModuleSupportBrowser ) {
      window.webraExternalModule[ featureName ]  = supportFeatureObject[ featureName ]
    }else{
      window.webraExternalModule[ featureName ] = () => {
        throw new Error( `This browser not support webraExternalModule.${featureName}, , please check your browser. `)
      }
    }
  })
}