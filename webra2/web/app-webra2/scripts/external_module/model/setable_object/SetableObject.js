import MessageListener from "../../non_activex_player/common/MessageListener.js"

let id = 1

export default class SetableObject{
  type = "SetableObject"
  origData // origData format : { "zone_a" : { type : "INT", val : 0 }}
  objectId = 0

  updateListener = new MessageListener()

  constructor( setableInfo ){
    this.origData = setableInfo.origData 
    this.objectId = id++
  }

  // Setable Object common interface for set
  compare = ( ) => { 
    // now zone info compare with orig zoneinfo same or diffrent 
    throw new Error('compare() must be implement.')
  }

  save = ( ) => {
    // now zone info conver to savable xml string
    throw new Error('save must be implement.')
  }

  update = () => {
    this.updateListener.callback( this )
  }
}
