import SetableObject from "../SetableObject.js"

export default class SetableOsdOption extends SetableObject{
  type = "SetableOsdOption"
  
  // Counter, Zone Object common attributes 
  showRuleInfo    = true // sw_obj_bb : BOOL
  showObjectBox   = true // sw_obj_id : BOOL
  showObjectTrack = true // sw_obj_tr : BOOL
  showObjectID    = true // sw_rule : BOOL
  
  constructor( osdOptionInfo ){
    super( osdOptionInfo )

    // this.showRuleInfo    = osdOptionInfo["sw_rule"]
    // this.showObjectBox   = osdOptionInfo["sw_obj_bb"]
    // this.showObjectTrack = osdOptionInfo["sw_obj_tr"]
    // this.showObjectID    = osdOptionInfo["sw_obj_id"]


    this.updateListener.addListener( () => {
      // this.save()
    })

  }

  save = () => {
    this.origData["sw_rule"].val = this.showRuleInfo   
    this.origData["sw_obj_bb"].val = this.showObjectBox  
    this.origData["sw_obj_tr"].val = this.showObjectTrack
    this.origData["sw_obj_id"].val = this.showObjectID   
  }

}

