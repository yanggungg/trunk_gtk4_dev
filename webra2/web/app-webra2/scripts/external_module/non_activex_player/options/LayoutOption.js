export default class LayoutOption{
  
  holderTemplateUrl
  layoutType
  layoutParams
  resizeCallback
  maxHolderSize 

  constructor( layoutOptionConfig = {
    holderTemplateUrl : "" ,
    layoutType : null ,
    layoutParams : null ,
    resizeCallback : null,
    maxHolderSize : 16
    } ){
    this.holderTemplateUrl = layoutOptionConfig.holderTemplateUrl
    this.layoutType = layoutOptionConfig.layoutType
    this.layoutParams = layoutOptionConfig.layoutParams
    this.resizeCallback = layoutOptionConfig.resizeCallback
    this.maxHolderSize = layoutOptionConfig.maxHolderSize
  }
  
}