
 export default class MessageListener{
    callbackQueue = []
    
    addListener = ( listener ) => {
      for( let callback of this.callbackQueue ){
        if( callback == listener ) {
          return 
        }
      }
      this.callbackQueue.push( listener );
    }
    
    
    removeListener = ( listener ) => {
      let index = -1;
      for( let i = 0; i < this.callbackQueue.length; i++ ){
        if( this.callbackQueue[i] == listener ) {
          index = i;
          break;
        }
      }
      if( index > -1 ){
        this.callbackQueue.splice( index , 1 );
      }
    }

    clear = () => {
      this.callbackQueue = []
    }
    
    
    callback = ( param ) => {
      if( this.callbackQueue.length == 0 ) {
        // //_testlog( "Message received. Please add listener.")
      }else{
        this.callbackQueue.forEach( ( listener ) => {
            param ? listener( param ) : listener() ;
          } 
        )
      }
    }
  }