  import { getParentDir } from "../../common/CommonFunc.js";
  import LayoutOption from "../options/LayoutOption.js"

  const defaultHolderTemplate = `${getParentDir( import.meta.url )}/video_holder/template/PureVideoHolderTemplate.html`;
  
  export const LAYOUT_TYPE = {
    TABLE : 0,
    SINGLE: 1,
  }
  
  export const DEFAULT_LAYOUT = {
    SINGLE_CHANNEL : new LayoutOption({
      holderTemplateUrl : defaultHolderTemplate,
      layoutType        : LAYOUT_TYPE.SINGLE,
      layoutParams      : { },
      maxHolderSize : 1
    }),
    LAYOUT_TABLE_6x6: new LayoutOption({
      holderTemplateUrl : defaultHolderTemplate,
      layoutType        : LAYOUT_TYPE.TABLE,
      layoutParams      : { layoutRows: 6, layoutCols: 6 },
      maxHolderSize: 36
    }),
    LAYOUT_TABLE_4x8 : new LayoutOption({
      holderTemplateUrl : defaultHolderTemplate,
      layoutType        : LAYOUT_TYPE.TABLE,
      layoutParams      : { layoutRows : 4, layoutCols : 8 },
      maxHolderSize : 32
    }),
    LAYOUT_TABLE_4x4 : new LayoutOption({
      holderTemplateUrl : defaultHolderTemplate,
      layoutType        : LAYOUT_TYPE.TABLE,
      layoutParams      : { layoutRows : 4, layoutCols : 4 },
      maxHolderSize : 16
    }),
    LAYOUT_TABLE_3x3 : new LayoutOption({
      holderTemplateUrl :defaultHolderTemplate,
      layoutType        :LAYOUT_TYPE.TABLE,
      layoutParams      :{ layoutRows : 3, layoutCols : 3 },
      maxHolderSize : 9
    }),
    LAYOUT_TABLE_2x2 : new LayoutOption({
      holderTemplateUrl :defaultHolderTemplate,
      layoutType        :LAYOUT_TYPE.TABLE,
      layoutParams      :{ layoutRows : 2, layoutCols : 2 },
      maxHolderSize : 4
    }),
    LAYOUT_TABLE_1x1 : new LayoutOption({
      holderTemplateUrl :defaultHolderTemplate,
      layoutType        :LAYOUT_TYPE.TABLE,
      layoutParams      :{ layoutRows : 1, layoutCols : 1 },
      maxHolderSize : 1
    })
  }
