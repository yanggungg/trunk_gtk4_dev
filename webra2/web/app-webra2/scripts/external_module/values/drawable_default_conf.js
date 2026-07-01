import Point from "../drawable/Point.js"

const getStyle = () => {
  return {
      color : 'red',
      font : {
        size : '2vh',
        weight : 'bold',
        borderColor : 'white'
      },
      lineWidth : 2,
      pointRadius : 3,
      alpha : 0.5
    }
  
}

const getHighlightStyle = () => {
  return  {
      color : 'white', 
      font : {
        size : '2vh',
        weight : 'bold',
        borderColor : 'white'
      },
      lineWidth : 5,
      pointRadius : 5,
      alpha : 0.5
    }
  
}

export const getAreaDrawableDefaultConf = () => {
  return {
    // Drawable Common
    show : true,
    style : getStyle(),
    highlightStyle : getHighlightStyle(),
    showTitle : true,
    title : "Title",
    // Rule Object Common
    controllable : true,
    // Zone Common
    showVertex : true,
    vertexRadius : 3,
    // Area
    vertexList : [],
    rateVertexList : [],
    vertexLimit : 16
  }
}

export const getLineDrawableDefaultConf = () => {
  return {
    // Drawable Common
    show : true,
    style : getStyle(),
    highlightStyle : getHighlightStyle(),
    showTitle : true,
    title : "Title",
    // Rule Object Common
    controllable : true,
    // Zone Common
    showVertex : true,
    vertexRadius : 3,
    // ArrowLine
    arrowHeight : 40,
    arrowWidth : 30,
    startPoint : new Point(0, 0 ),
    endPoint : new Point(0, 0 ),
    rateStartPoint : new Point(0 , 0),
    rateEndPoint : new Point(0 , 0)
  }
}

export const getCounterDrawableDefaultConf = () => {
  return {
    // Drawable Common
    show : true,
    style : getStyle(),
    highlightStyle : getHighlightStyle(),
    showTitle : true,
    title : "Title",
    // Rule Object Common
    controllable : true,
    // Counter
    count : 0,
    vertexList : [],
    rateVertexList : [],
    countFont : `2vh "bold"`
  }
}