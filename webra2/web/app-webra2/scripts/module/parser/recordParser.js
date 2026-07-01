/**************************************************************************

**************************************************************************/
'use strict';

angular.module('webra.module.recordparser',[
  ])
  .factory('recordParserModule', function ($rootScope) {
    var parser = {};

    var resol = {
      'B' : '352x240',
      'C' : '704x240',
      'D' : '704x480',
      'E' : '704x480', /*'704x480p'*/
      'F' : '352x288',
      'G' : '704x288',
      'H' : '704x576',
      'I' : '704x576', /*'704x576p'*/
      'J' : '640x480',
      'K' : '720x480',
      'L' : '720x576',
      'M' : '800x600',
      'N' : '1024x768',
      'O' : '1280x1024',
      'P' : '1600x1200',
      'Q' : '1280x720',
      'R' : '1920x1080',
      'S' : '640x352',
      'T' : '640x360',
      'U' : '640x360', /*'640x360I',*/
      'V' : '1280x720', /*'1280x720I',*/
      'W' : '1920x1280', /*'1920x1280I',*/
      'X' : '640x400',
      'Y' : '800x450',
      'Z' : '1440x900',
      'a' : '960x480',
      'b' : '960x576',
      'c' : '320x180',
      'd' : '2304x1296',
      'e' : '2048x1536',
      'f' : '2560x1440',
      'g' : '2688x1520',
      'h' : '2560x1600',
      'i' : '2560x1920',
      'j' : '2592x1920',
      'k' : '2592x1944',
      'l' : '2992x1680',
      'm' : '2880x1800',
      'n' : '3200x1800',
      'o' : '2880x2160',
      'p' : '3072x2048',
      'q' : '3200x2400',
      'r' : '3840x2160',
      's' : '2592x1520',
      '1': '3000x3000',
      '2': '2048x2048',
      '3': '1280x1280',
      '4': '640x640',
      '5': '320x320'
    };

    /*
     * fpsTable ( Bit -> Symbol )
     * fpsTable2( Bit <- Symbol )
     * fps_nt| fps_pal ( Symbol-> Real Numeric)
     *
     * FPS(NTSC) :
     *  0      : G : (0fps)
     *  1 << 0 : F : (1fps)
     *  1 << 1 : E : (2)
     *  1 << 2 : D : (4|3)
     *  1 << 3 : C : (7|6)
     *  1 << 4 : B : (15|12)
     *  1 << 5 : A : (30fps|25fps)
     */

    var fpsTable = {
      0:"G",
      1:"F",
      2:"E",
      4:"D",
      8:"C",
      16:"B",
      32:"A"
    };

    var fpsTable2 = {
      "G":0,
      "F":1,
      "E":2,
      "D":4,
      "C":8,
      "B":16,
      "A":32
    };

    /*
     * fpsCalc_nt
     * fpsCalc_pal
     * Table for FPS Convert
     */
    var fpsCalc_nt = {
      'A': '30.0',
      'B': '15.0',
      'C': '7.5',
      'D': '3.75',
      'E': '1.87',
      'F': '0.938',
      'G': '0'
    };

    var fpsCalc_pal = {
      'A': '25.0',
      'B': '12.5',
      'C': '6.25',
      'D': '3.125',
      'E': '1.563',
      'F': '0.781',
      'G': '0'
    };

    var fps_nt = {
      'A': '30',
      'B': '15',
      'C': '7',
      'D': '3',
      'E': '2',
      'F': '1',
      'G': '0'
    };

    var fps_pal = {
        'A': '25',
        'B': '12',
        'C': '6',
        'D': '3',
        'E': '2',
        'F': '1',
        'G': '0'
      };

    /*
    else
    {
      var fps_pal = {
        'A': '25',
        'B': '12',
        'C': '6',
        'D': '3',
        'E': '2',
        'F': '1',
        'G': '0'
      };
    }*/

    parser.initparser = function()
    {
      //get model.
      $rootScope.$on('device:info:model', function(event, data) {
        if( data.indexOf("ATM") >= 0 || data.indexOf("ANF") >= 0)
        {
          fps_pal = {
            'A': '25',
            'B': '13',
            'C': '7',
            'D': '3',
            'E': '2',
            'F': '1',
            'G': '0'
          };
        }
      });
    }

    parser.parseResol = function(param_key)
    {
      return resol[param_key];
    }

    parser.parseFPStoBit = function(param_key)
    {
      return fpsTable[param_key];
    }

    parser.parseBittoFPS = function(param_key)
    {
      return fpsTable2[param_key];
    }

    parser.parseCalcFPStoSymbol = function(param_key, param_analogformat)
    {
      if(param_analogformat.toUpperCase().indexOf("NTSC") >= 0)
      {
        return fpsCalc_nt[param_key];
      }
      else if(param_analogformat.toUpperCase().indexOf("PAL") >= 0)
      {
        return fpsCalc_pal[param_key];
      }
      else
      { //param_analogformat is not NTSC or PAL
        return undefined;
      }
    }

    parser.parseFPStoSymbol = function(param_key, param_analogformat)
    {
      if(param_analogformat == undefined
        && param_analogformat.toUpperCase().indexOf("NTSC") < 0
        && param_analogformat.toUpperCase().indexOf("PAL") < 0)
      {
        return fpsTable2[param_key];
      }
      else if(param_analogformat.toUpperCase().indexOf("NTSC") >= 0)
      {
        return fps_nt[param_key];
      }
      else if(param_analogformat.toUpperCase().indexOf("PAL") >= 0)
      {
        return fps_pal[param_key];
      }

    }

    return parser;
  })
  .run(function (recordParserModule) {
    recordParserModule.initparser();
  });
