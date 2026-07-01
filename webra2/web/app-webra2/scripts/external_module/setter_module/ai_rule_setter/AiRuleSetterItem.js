import SetterModule from "../SetterModule.js";
import { addChangeEvent, addClass, addClickEvent,  addFocusOutEvent,  addKeyDownEvent,  addMouseLeaveEvent,  addMouseOverEvent,  appendElem,  convertToHexRgb,  createElem,  defaultElem, deselectElem, hideElem, isSameBackgroundColor, selectElem, setParentPopupable, showElem, turnImageGray, turnOffImageGray } from "../../common/CommonFunc.js";
import { lang } from "../../language/Language.js";
import { SELECTABLE_RULE_COLOR_LIST } from "../../values/rule_color.js";
import { DETECT_INTERVAL } from "../../model/setable_object/rule/ObjectDetectEvent.js";
import rule_type from "../../values/rule_type.js";
import imgPath from "../../values/imgPath.js";


const iconPath = `${imgPath}/icon`
const ITEM_TYPE = {
  NORMAL : 0,
  CLOSABLE_POPUP : 1,
  TOOLTIP : 2
}

export default class AiRuleSetterItem extends SetterModule{
  static template = ( childTemplate, option ) =>{
    let template = ''

    if( option.closablePopupOption && option.closablePopupOption.apply ){
      template = 
      `<span class="close">X</span>
      ${childTemplate}
      <div class="button_wrapper">
        <button type="button" class="ok">${lang("OK")}</button>
        <button type="button" class="cancel">${lang("CANCEL")}</button>
      </div>`
    }else{
      template = childTemplate
    }

    return template
	}

  name

  //extra elem
  close
  closeEvent
  ok
  okEvent
  cancel
  cancelEvent

  #type
  #popupChildren = []

  constructor( elem, childTemplate, name
    , itemOption  = { 
      closablePopupOption : {
        apply : false,
        close : {
          show : false,
          beforeClose : () => { return true }
        },
        ok : {
          show : false,
          beforeOk : () => {return true }
        },
        cancel : {
          show : false,
          beforeCancel : () => {return true }
        }
        
      },
      tooltipPopupOption : {
        apply : false
      }
    } ) {
    super( elem , AiRuleSetterItem.template( childTemplate, itemOption ) )
    this.name = name

    if( itemOption.closablePopupOption && itemOption.closablePopupOption.apply ){
      const popupOpton = itemOption.closablePopupOption
      if( !( popupOpton.close.show 
        || popupOpton.ok.show 
        || popupOpton.cancel.show ) ){
          throw new Error( " Closable popup must show least one close ui ")
      }

      this.#type = ITEM_TYPE.CLOSABLE_POPUP
      this.elem.classList.add( 'popup' )
      setParentPopupable( this.elem )

      if( popupOpton.close.show ){
        this.elem.classList.add( 'closable' )
      }

      if( popupOpton.ok.show || popupOpton.cancel.show ){
        this.elem.classList.add( 'okable' )
      }

      this.hide()

      this.close = this.getElem( ".close" )
      this.closeEvent = ( evt ) => {
        if( popupOpton.close.beforeClose() ){
          this.hide()
        }
      }
      if( !popupOpton.close.show ){ hideElem( this.close ) }
      addClickEvent( this.close, this.closeEvent )

      this.ok = this.getElem( ".ok" )
      this.okEvent = ( evt ) => {
        if( popupOpton.ok.beforeOk() ){
          this.hide()
        }
      }
      if( !popupOpton.ok.show ){ hideElem( this.ok ) }
      addClickEvent( this.ok, this.okEvent )

      this.cancel = this.getElem( ".cancel" )
      this.cancelEvent = ( evt ) => {
        if( popupOpton.cancel.beforeCancel() ){
          this.hide()
        }
      }
      if( !popupOpton.cancel.show ){ hideElem( this.cancel ) }
      addClickEvent( this.cancel, this.cancelEvent )

      AiRuleSetterItem.closableItemList.push( this )
    }
    else if( itemOption.tooltipPopupOption && itemOption.tooltipPopupOption.apply ){

      this.#type = ITEM_TYPE.TOOLTIP
      setParentPopupable( this.elem )
      this.elem.classList.add( 'popup' )
      this.elem.classList.add( 'tooltip' )
      this.elem.innerHTML = `<span>${this.name}</span>`
      this.hide()

      AiRuleSetterItem.closableItemList.push( this )
    }else{

      this.#type = ITEM_TYPE.NORMAL

    }

  }

  tooltipSet = ( targetElem = defaultElem() ) => {
    const targetRectModel = targetElem.getBoundingClientRect()
    this.elem.style.top = `${targetRectModel.y}px`
    this.elem.style.left = `${targetRectModel.x}px`
    this.elem.style.transform = `translate( calc( -50% + ${ targetElem.offsetWidth / 2 }px ), calc( -100% - 5px ) ) ` // -5px is tooltip triangle size
  }

  popupSet = ( targetElem = defaultElem() ) => {
    this.elem.style.top = targetElem.offsetTop + targetElem.offsetHeight + targetElem.style.paddingBottom + 'px'
    this.elem.style.left = targetElem.offsetLeft + 'px'
  }

  setName = ( newName ) => {
    this.name = newName

    if( this.#type == ITEM_TYPE.TOOLTIP ){
      this.getElem( "span" ).innerText = this.name
    }
  }


  static closableItemList = []
  static clearClosableItemList = () => {
    this.closableItemList = []
  }
  static closeAll = () => {
    this.closableItemList.forEach( ( item ) => {
      item.hide()
    })
    this.clearClosableItemList()
  }

  static getDefaultTooltip = ( tootipMessage ) => {
    return new AiRuleSetterItem( createElem( "<div></div>" )[0], "", tootipMessage,
		{
			tooltipPopupOption : {
				apply:true
			}
		})
  }

  static addTooltipEvent = ( target, tooltip, tooltipMessage ) => {
    if( !tooltip ) {
      tooltip = AiRuleSetterItem.getDefaultTooltip( tooltipMessage )
    }
    tooltip.hide()

    if( target instanceof SetterModule ){
      target = target.elem
    }

    addMouseOverEvent( target, () => {
      tooltip.tooltipSet( target )
      tooltip.show()
    })
    addMouseLeaveEvent( target, () => {
      tooltip.hide()
    })
    
  }
}

export class Name extends AiRuleSetterItem{

	static querySelector = "rule_name"
	static template = ( placeHolder ) => {
		return `
		<multilang_label>${lang("NAME")} :</multilang_label>
		<div class="name_wrapper">
			<span class="static_name">
				<span class="name"></span>
				<img class="setup_icon"></span>
			</span>
			<input class="editable_name" type="text" placeholder="ex) ${placeHolder}"/>
		</div>
		`
	}

	ruleName
	isEditableMode
	staticNameWrapperElem = defaultElem()
	staticNameElem = defaultElem()
	editableNameElem = defaultElem()

	overflowTooltip 

	constructor( elem, name ="NAME", isEditableMode = false, ruleName = "ZONE1", placeHolder = "ZONE1", changeCallback ){
		super( elem, Name.template( placeHolder ), name )

		this.isEditableMode = isEditableMode 
		this.ruleName = ruleName

		this.staticNameWrapperElem = this.getElem( ".static_name" )
		this.staticNameElem = this.getElem( ".static_name>.name" )
		this.getElem(".static_name>.setup_icon").src = `${iconPath}/small_set.png`

		this.editableNameElem = this.getElem( ".editable_name")

		
		this.#turnEditableMode( this.isEditableMode )
		this.editableNameElem.value = this.ruleName
		this.staticNameElem.innerText = this.ruleName

		this.overflowTooltip = new AiRuleSetterItem( createElem("<div></div>")[0], "", this.ruleName,
			{
				tooltipPopupOption : {
					apply:true
				}
			} 
		)
		appendElem( this.getElem(".name_wrapper"), this.overflowTooltip )
		
		addMouseOverEvent( this.staticNameElem, () => {
			if( this.#isOverflow() ){
				this.overflowTooltip.tooltipSet( this.staticNameElem )
				this.overflowTooltip.show()
			}
		})

		addMouseLeaveEvent( this.staticNameElem, () => {
			this.overflowTooltip.hide()
		})


		addClickEvent( this.staticNameWrapperElem, ( evt ) => {
			this.#turnEditableMode( true )
		})

		addChangeEvent( this.editableNameElem, ( evt ) => {
			if( this.editableNameElem.value == "" ){
				this.editableNameElem.value = this.ruleName
			}else{
				this.ruleName = this.editableNameElem.value
				this.overflowTooltip.setName( this.ruleName )
				this.staticNameElem.innerText = this.ruleName
			}
			changeCallback( this.editableNameElem.value )
		})

		addFocusOutEvent( this.editableNameElem, (evt) => {
			this.#turnEditableMode( false )
		})
	}

	#turnEditableMode = ( editableMode ) => {
		this.isEditableMode = editableMode
		if( editableMode ){
			hideElem(this.staticNameWrapperElem)
			showElem(this.editableNameElem)
			this.editableNameElem.focus()
		}else{
			hideElem(this.editableNameElem)
			showElem(this.staticNameWrapperElem)
		}
	}

	#isOverflow = () => {
		return this.staticNameElem.offsetWidth < this.staticNameElem.scrollWidth
	}
}

export class Active extends AiRuleSetterItem{
	
	static querySelector = "active"
	static template = () =>{ return `
	<input type="checkbox">
	<span class="round_slider"></span>
	`
	}
	
	activation
	activeChangeCallback
	checkElem = defaultElem()
	sliderElem = defaultElem()

	tooltip

	constructor( elem = createElem(`<${Active.querySelector}/>`), name ="ACTIVE", activation = false, activeChangeCallback = ( activation ) => { } ){
		super( elem, Active.template(), name )

		this.activation = activation
		this.activeChangeCallback = activeChangeCallback
		
		this.checkElem = this.getElem( "input" )
		this.sliderElem = this.getElem( ".round_slider" )

		//init checked
		this.checkElem.checked = activation


		this.tooltip = new AiRuleSetterItem( createElem( "<div></div>" )[0], "", this.activation ? lang("ACTIVE") : lang("DISABLE"),
		{
			tooltipPopupOption : {
				apply:true
			}
		})
		this.append( this.tooltip )

		this.addMouseOver( ( evt ) => {
			this.tooltip.tooltipSet( this.elem )
			this.tooltip.show()
		})

		this.addMouseLeave( ( evt ) => {
			this.tooltip.hide()
		})

		//set click event to slider

		addClickEvent( this.sliderElem, (evt) => {
			this.activation = !this.activation
			this.tooltip.setName( this.activation ? lang("ACTIVE") : lang("DISABLE") )
			this.checkElem.checked = this.activation
			activeChangeCallback( this.activation )

			evt.stopPropagation()
		})

	}


}

export class Plus extends AiRuleSetterItem{
	
	static querySelector = ".plus"
	static template = () => {
		return `
		<div class="plus_icon">+</div>
		<div class="addable_popup_content">
			<!-- popup instance -->
		</div>`
	}

	plusElem = defaultElem()
	addablePopupContentElem 
	
	constructor( elem, name ="PLUS", addablePopupContent = new AiRuleSetterItem() ){
		super( elem, Plus.template(), name )

		this.plusElem                = this.getElem( ".plus_icon" )
		this.addablePopupContentElem = this.getElem( ".addable_popup_content" )

		appendElem( this.addablePopupContentElem, addablePopupContent.elem )

		addClickEvent( this.plusElem, ( evt ) => {
			if( !addablePopupContent.isShow() ){
				addablePopupContent.show()
			}else{
				addablePopupContent.cancelEvent()
			}
		})
	}

}


export class CheckableItem extends AiRuleSetterItem{

  static querySelector = ""
  static  template = ( childTemplate ) => {
    return `<input class="checkable_input" type="checkbox"/>
    ${childTemplate}
    `
  }
  
  checkElem
  checked 
  checkCallback

  constructor( elem, name ="", childTemplate, checked, checkCallback ){
    super( elem, CheckableItem.template( childTemplate ), name )

    this.checked = checked
    this.checkCallback = checkCallback
    this.checkElem = this.getElem( 'input[type="checkbox"]')
    this.checkElem.checked = checked
    this.checked ? this.addClass( "checked" ) : this.removeClass( "checked" )
    
  }

  check = ( checked ) => {
    this.checked = checked ? checked : !this.checked
    this.checkElem.checked = this.checked
    this.checkCallback( this.checked )
    this.checked ? this.addClass( "checked" ) : this.removeClass( "checked" )
  }

  
}


export class CheckableImage extends CheckableItem{

  static querySelector = `checkable[data-type="image"]`
  static template = () => {
    return `<img class="item_image" src="" />`
  }
 
	imageElem  

  constructor( elem, name ="", imgSrc, checked, checkCallback, imageOnloadCallback  ){
    super( elem, name, CheckableImage.template(), checked, checkCallback  )

    this.imageElem = this.getElem( ".item_image")
    this.imageElem.src = imgSrc
    hideElem( this.imageElem )

    this.imageElem.onload = () => {
      showElem( this.imageElem )
      imageOnloadCallback( true )
    }
    this.imageElem.onfail = () => {
      imageOnloadCallback( false )
    }

    this.checked ? turnOffImageGray( this.imageElem ) : turnImageGray( this.imageElem )

    this.addClick( () => {
      this.check()
      this.checked ? turnOffImageGray( this.imageElem ) : turnImageGray( this.imageElem )
    })

  
  }
  
}


export class CheckableText extends CheckableItem{
 
  static querySelector = "checkable_text"
  static template = () => {
    return `<div class="item_text"></div>`
  }
	textElem  

  constructor( elem, name ="", checked, checkCallback  ){
    super( elem, name, CheckableText.template(), checked, checkCallback  )

    this.textElem = this.getElem( ".item_text")
    this.textElem.innerText = name

    addClickEvent( this.textElem , ( evt ) => {
      this.check()
    })

  
  }
  
}


export class DeletableText extends AiRuleSetterItem{

  static querySelector = ".deletable_text"
  static template = () => {
    return `
    <div class="text"></div>
    <div class="delete">X</div>
    `
  }

  deleteElem
	textElem  

  constructor( elem, name ="", deleteCallback  ){
    super( elem, DeletableText.template(), name )

    this.textElem = this.getElem( ".text")
    this.deleteElem = this.getElem( ".delete")

    this.textElem.innerText = name

    addClickEvent( this.deleteElem , ( evt ) => {
      
      if( deleteCallback( name ) ){
        this.remove()
      }
    })
  }
  
}


export class DetectObjectList extends AiRuleSetterItem{
  
	static querySelector = ".detect_object_list"
  static template = ( nonEditableObjectList, editableObjectList ) => {
    let checkableItemListTemplate  = ""
    let deleatableItemListTemplate = ""
  
    nonEditableObjectList.forEach( ( obj ) => {
      checkableItemListTemplate += `<${CheckableText.querySelector} data-type="${obj.type}"></${CheckableText.querySelector}>`
    })
  
    editableObjectList.forEach( ( obj ) => {
      deleatableItemListTemplate += `<div class="deletable_text"></div>`
    })
  
    return `
      ${checkableItemListTemplate}
      ${deleatableItemListTemplate}
      <div class="plus"></div>
    ` 
  }

  nonEditableObjectList  = []
  nonEditableElemList    = []
  
  editableObjectList     = []
	deletableTextMap       = {}

  plus
  addEditableTextPopup

  listChangeCallback

	constructor( 
    elem, 
    name                  = "", 
    nonEditableObjectList = non_editable_object_list, 
    editableObjectList    = [],
    listChangeCallback    = () => {}
  ){
		super( elem, DetectObjectList.template( nonEditableObjectList, editableObjectList  ), name )

    this.nonEditableObjectList  = nonEditableObjectList
    this.editableObjectList     = editableObjectList
    this.listChangeCallback     = listChangeCallback

    this.nonEditableObjectList.forEach( ( obj ) => {
      const checkableText = new CheckableText( this.getElem( `${CheckableText.querySelector}[data-type="${obj.type}"`), lang(obj.name), obj.selected, ( checked ) => {
        obj.selected = checked
        if( !this.listChangeCallback( ) ){
          checkableText.check( !checked ) 
        }
      })
      this.nonEditableElemList.push( checkableText )
    })

    this.getElemAll( ".deletable_text" ).forEach( ( elem, idx ) => {
      const obj = this.editableObjectList[idx]
      this.deletableTextMap[ obj.name ] =  this.createDeletableText( elem, obj )
    })

    this.addEditableTextPopup = new AiRuleSetterItem( 
      document.createElement("div"), 
      `
      <div class="flex space_between" style="width:160px;">
				<span style="display:inline-block; width:20%;">${lang("OBJECT")} : </span>
				<input style="width:75%" type='text'/>
			</div>
      `, 
      "", 
      {
        closablePopupOption : {
          apply : true,
          ok : {
            beforeOk : () => {
              const addText = this.addEditableTextPopup.getElem("input").value.trim()
              if(  addText != "" ){
                if( !this.deletableTextMap[ addText ] ){
                  const addedObj = { name : addText }

                  this.editableObjectList.push( addedObj )
                  let newDeleteableTextElem = this.append( `<div class="deletable_text"></div>`)[0]
                  this.elem.insertBefore( newDeleteableTextElem, this.plus.elem )
                  this.deletableTextMap[ addText ] = this.createDeletableText( newDeleteableTextElem, addedObj )
                  
                  this.addEditableTextPopup.getElem("input").value = ""

                  this.listChangeCallback( )
                  return true
                }else{ 
                  //todo:show warnning message about text is aleady exist
                  return false  
                }
              }else{
                //todo:show warnning message about text is empty 
                return false
              }
            },
            show : true
          },
          cancel : {
            beforeCancel : () => { 
              this.addEditableTextPopup.getElem("input").value = ""
              return true 
            },
            show : true
          },
          close : {
            beforeClose : () => { 
              this.addEditableTextPopup.getElem("input").value = ""
              return true 
            },
            show : true
          }
        }
      } 
    )

    this.plus = new Plus( this.getElem( Plus.querySelector ), "PLUS", this.addEditableTextPopup )

    hideElem( this.plus.elem )
	}

  
  createDeletableText = ( elem, obj ) => {
    return new DeletableText( elem, obj.name, 
      ( ) => {
        const textIdx = this.editableObjectList.findIndex( ( findObj ) => { return findObj.name == obj.name } )
        const deleted = this.editableObjectList.splice( textIdx, 1 ) 
        
        if( this.listChangeCallback( ) ){
          delete this.deletableTextMap[ obj.name ]
          return true 
        }else{
          this.editableObjectList.splice( textIdx, 0, deleted )
          return false
        }
      }
    )
  }

}

export class ColorPalette extends AiRuleSetterItem{

  static querySelector = "color_palette"
	static template = ( ) => {
		let template = ""
	
		SELECTABLE_RULE_COLOR_LIST.forEach( ( color ) => {
			let css = `background-color:${color} !important; opacity:1 !important;`
			template += `<div class="selectable_color plat_shadow" style="${css}"></div>`
		})
		
		return template
	}
	
	colorPaletteElem = defaultElem()
	selectableColorElemList = [ defaultElem() ]
  colorSelectCallback

  constructor( elem, name = "COLOR PALETTE", itemOption, initColor, colorSelectCallback ){
    super( elem, ColorPalette.template(), name, itemOption )
		this.initColorPalette( initColor )
    this.colorSelectCallback = colorSelectCallback
  }

  switchSelected = ( selectedElem ) => {
    for( const elem of this.selectableColorElemList ){
      if( elem != selectedElem ){
        deselectElem( elem )
      }
      else{
        selectElem( elem )
      }
    }

    this.colorSelectCallback( selectedElem.style.backgroundColor )
  }

	initColorPalette = ( color ) => {
		this.selectableColorElemList = this.getElemAll( ".selectable_color" )

		for( const elem of this.selectableColorElemList ){
			if( isSameBackgroundColor( elem, color ) ) {
				selectElem( elem )
			}

			addClickEvent( elem, ( evt ) => {
				this.switchSelected( elem )
				evt.stopPropagation()
			})
		}
	}

}


export class Color extends AiRuleSetterItem{

	static querySelector = "color"
	static template = () => {
		return `
		<div class="selected_color plat_shadow"></div>
		<color_palette></color_palette>
		`
	}
	
	color = SELECTABLE_RULE_COLOR_LIST[0]
	selectedColorElem = defaultElem()
	colorPalette
	ruleColorChangeCallback
	disableSelect 

	#checkColorSelectable = ( color, colorList  ) => {
		
		for( let c of colorList ){
			if( color == c ){
				return true 
			}
		}
		throw new Error("SetableRule displayColor is not selectable, please check displayColor value")
		
	}

	constructor( elem, name ="COLOR", color = SELECTABLE_RULE_COLOR_LIST[0], changeCallback, disableSelect ){
		super( elem, Color.template(), name )

		this.#checkColorSelectable( color, SELECTABLE_RULE_COLOR_LIST )

		this.disableSelect = disableSelect 
		this.selectedColorElem = this.getElem( ".selected_color" )
		
		this.color = color
		this.setSelectedColorElem( this.color )

		this.ruleColorChangeCallback = changeCallback 

		this.colorPalette = new ColorPalette( 
			this.getElem( ColorPalette.querySelector ), 
			"COLOR PALETTE",
			{
				closablePopupOption : {
					apply  : true,
					ok     : {
						show : false
					},
					cancel : {
						show : false
					},
					close  : {
						beforeClose : () => { return true },
						show        : true
					}
				}
			} ,
			this.color,
			this.selectColor
		)

	}

	selectColor = ( color ) => {
		this.color = convertToHexRgb( color )
		this.selectedColorElem.style.backgroundColor = color
		this.ruleColorChangeCallback( this.color )
	}

	setSelectedColorElem = ( color ) => {
		this.selectedColorElem.style.backgroundColor = color
		if( !this.disableSelect ){
			addClickEvent( this.selectedColorElem, ( evt ) => {
				if( this.colorPalette.isShow() ){
					this.colorPalette.hide()
				}else{
					this.colorPalette.show()
				}
				evt.stopPropagation()
			})
		}
	}



}


export class DetectEventItem extends AiRuleSetterItem{

	static querySelector = "detect_event"
	static template = () => {
		return `
		<checkable data-type="image"></checkable>
		<div class="name"></div>
		<div class="interval"></div>
		<div class="collapse_arrow">
			<button type="button" class="plat_shadow">▼</button>
		</div>
		`
	}
	
	imageElem 
	
	nameTooltip
	intervalPopup
	checkableImage 
	collapseArrowBtn

	constructor( elem, name ="DETECT EVENT", imgSrc, useInterval, title, enable, interval, changeCallback ){
		super( elem, DetectEventItem.template(), name )

		this.imageElem    = this.getElem( ".image" )
		
		this.nameTooltip  = new AiRuleSetterItem( this.getElem(".name"), "", title,
			{
				tooltipPopupOption : { 
					apply: true
				}
			}
		)

		this.intervalPopup = new AiRuleSetterItem(
      this.getElem(".interval"), 
      `
			<div class="flex space_between" style="width:160px;">
				<span style="display:inline-block; width:50%;">${lang("TIME")} : </span>
				<input style="flex-grow:1" type='number' min="${DETECT_INTERVAL.MIN}" max="${DETECT_INTERVAL.MAX}" value="${interval}"/>
				<span style="display:inline-block; width:30%;">${lang("SEC")}</span>
			</div>
			`, 
			"",
      {
        closablePopupOption : {
          apply : true,
          ok : {
            beforeOk : () => {
              const intervalValue = parseInt( this.intervalPopup.getElem("input").value.trim() )
              if(  intervalValue != 0 ){
								interval = intervalValue
								changeCallback( enable, interval )
								return true
              }
            },
            show : true
          },
          cancel : { 
            beforeCancel : () => { 
              this.intervalPopup.getElem("input").value = interval
              return true 
            }, show : true 
          },
          close : { 
            beforeClose : () => { 
              this.intervalPopup.getElem("input").value = interval
              return true 
            }, show : true 
          }
        }
      } 
    )

		this.collapseArrowBtn = this.getElem(".collapse_arrow>button")

		if( !useInterval ){
			hideElem( this.collapseArrowBtn ) 
		}else{
			this.collapseArrowBtn.disabled = !enable
			addClickEvent(  this.collapseArrowBtn , () => {
				this.intervalPopup.popupSet( this.collapseArrowBtn )
				this.intervalPopup.isShow() ? this.intervalPopup.hide() : this.intervalPopup.show() 
			})
		
		}

		this.checkableImage = new CheckableImage( 
			this.getElem( CheckableImage.querySelector ), 
			"", 
			imgSrc,
			enable,
			( checked ) => {
				enable = checked
				this.collapseArrowBtn.disabled = !enable
				changeCallback( checked, interval ) 
			},
			( imgLoadSuccess ) => {
				if( imgLoadSuccess ){}
			}
		)

		addMouseOverEvent( this.checkableImage.elem , ( evt ) => {
			this.nameTooltip.tooltipSet( this.elem )
			this.nameTooltip.show()
		})
		addMouseLeaveEvent( this.checkableImage.elem , ( evt ) => {
			this.nameTooltip.hide()
		})

	}
	
	setEnable = ( enable ) => {
		this.checkableImage.check( enable )
	}

}


export class Type extends AiRuleSetterItem{

	static querySelector = "rule_type"
	static template = ( typeImage, typeName ) => {
		return `
		<img class="type_image" src="${typeImage}">
		${typeName}
		`
	}

	imageElem 
	
	constructor( elem, name ="TYPE", ruleType = rule_type.AREA ){
		super( elem, Type.template( ruleType.typeImage, lang(ruleType.typeName) ), name )

		this.imageElem = this.getElem( ".type_image" )
		if( ruleType.typeImage == "" ){
			hideElem( this.imageElem )
		}
	}

}
	
export class RuleAddList extends AiRuleSetterItem{

	static querySelector = "rule_add_list"
  static template = () => {
    return `
    <select_line class="area">${lang("AREA")}</select_line>
    <select_line class="line">${lang("LINE")}</select_line>
    <select_line class="counter">${lang("COUNTER")}</select_line>
    `
  }
	
	warnningTooltip
  selectAreaTypeElem
  selectLineTypeElem
  selectCounterTypeElem

	constructor( 
    elem = createElem(`<${RuleAddList.querySelector}/>`), 
    name ="ADD LIST", 
    nowRuleInfo = {
      nowRuleList  : [],
      zoneLimit    : 0,
      counterLimit : 0
     } ,
    addSelectCallback = ( ruleType ) => { }
    ){
		super( elem, RuleAddList.template(), name )

		
    this.selectAreaTypeElem     = this.getElem(".area")
    this.selectLineTypeElem     = this.getElem(".line")
    this.selectCounterTypeElem  = this.getElem(".counter")

    let tooltipTextFormat = lang("You can set up to %s rules.")
    
    this.warnningTooltip = AiRuleSetterItem.getDefaultTooltip( tooltipTextFormat )
    this.append( this.warnningTooltip )

    let zoneCount = 0
    let counterCount = 0 
    nowRuleInfo.nowRuleList.forEach( ( rule ) => {
      switch( rule.ruleType ) {
        case rule_type.AREA :
        case rule_type.LINE :
          zoneCount++
          break;
        case rule_type.COUNTER:
          counterCount++
      }
    })
    
    if( zoneCount < nowRuleInfo.zoneLimit ){
      addClickEvent( this.selectAreaTypeElem    , ( evt ) => {
        evt.stopPropagation()
        addSelectCallback( rule_type.AREA )
      })
      addClickEvent( this.selectLineTypeElem    , ( evt ) => {
        evt.stopPropagation()
        addSelectCallback( rule_type.LINE )
      })
    } else{
      addClass( this.selectAreaTypeElem , "disabled")
      addClass( this.selectLineTypeElem , "disabled")

      this.warnningTooltip.setName( tooltipTextFormat.format( nowRuleInfo.zoneLimit ) )
      AiRuleSetterItem.addTooltipEvent( this.selectAreaTypeElem, this.warnningTooltip )
      AiRuleSetterItem.addTooltipEvent( this.selectLineTypeElem, this.warnningTooltip )
      
    }

    if( counterCount < nowRuleInfo.counterLimit ){
      addClickEvent( this.selectCounterTypeElem , ( evt ) => {
        evt.stopPropagation()
        addSelectCallback( rule_type.COUNTER )
      })
    }else{
      addClass( this.selectCounterTypeElem , "disabled")
      this.warnningTooltip.setName( tooltipTextFormat.format( nowRuleInfo.counterLimit ) )
      AiRuleSetterItem.addTooltipEvent( this.selectCounterTypeElem, this.warnningTooltip )
    }

	}

}
