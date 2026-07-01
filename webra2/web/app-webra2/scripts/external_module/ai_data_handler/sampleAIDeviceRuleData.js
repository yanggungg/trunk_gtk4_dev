export default {
  "0": {
      "event_type": "Intrusion",
      "name": "[채널 1]침입 감지-01",
      "points": {
          "0": {
              "x": 0.008750000037252903,
              "y": 0.0022219999227672815
          },
          "1": {
              "x": 0.9837499856948853,
              "y": 0.019999999552965164
          },
          "2": {
              "x": 0.9787499904632568,
              "y": 0.9888889789581299
          },
          "3": {
              "x": 0.011250000447034836,
              "y": 0.9733330011367798
          },
          "4": {
              "x": 0.008750000037252903,
              "y": 0.0022219999227672815
          }
      }
  },
  "count": 1
}
const sampleAIDeviceRuleEventData = {
    "topic": "RuleEngine/Event/Intrusion",
    "timestamp": 1643182363.334,
    "eventdata": {
        "event_info": {
            "caption": "Intrusion",
            "title": "[ì±ë 1]ì¹¨ì ê°ì§-01, person",
            "description": "NonActivex AiSetter AiDevice Action"
        },
        "trigger_info": {
            "trigger_id": 1,
            "trigger_name": "[ì±ë 1]ì¹¨ì ê°ì§-01",
            "trigger_type": "Intrusion",
            "timestamp_us": 1643182363.334,
            "sys_ts_us": 1643171568.175524,
            "vid_ts_us": 1643182363.334,
            "rule_id": 1,
            "rule_name": "NonActivex AiSetter AiDevice Action",
            "counter": {
                "value": [
                    55256
                ],
                "is_init_cnt": false
            },
            "object_list": [
                {
                    "bbox": {
                        "x0": 0.1447799950838089,
                        "y0": 0.02652999944984913,
                        "x1": 0.7333499789237976,
                        "y1": 0.9856899976730347
                    },
                    "class": "person",
                    "score": 0.24,
                    "track_id": 5931
                },
                {
                    "bbox": {
                        "x0": 0.1510400027036667,
                        "y0": 0.0055599999614059925,
                        "x1": 0.4354200065135956,
                        "y1": 1
                    },
                    "class": "person",
                    "score": 0.17,
                    "track_id": 5933
                }
            ],
            "zone": [
                {
                    "x": 0.00875,
                    "y": 0.002222
                },
                {
                    "x": 0.98375,
                    "y": 0.02
                },
                {
                    "x": 0.97875,
                    "y": 0.988889
                },
                {
                    "x": 0.01125,
                    "y": 0.973333
                }
            ]
        }
    },
    "_nvr_channel": -1
}