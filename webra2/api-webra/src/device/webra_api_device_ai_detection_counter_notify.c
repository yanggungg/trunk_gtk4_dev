#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"
#include "nf_dva_event.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_dlva_counter_notify_func()
{
  gint ret = TRUE;
  guint ch = 0;
  guint index_for_loop = 0;
  guint idz_human_item_cnt = 0;
  guint idz_vehicle_item_cnt = 0;
  guint idz_animal_item_cnt = 0;

  gchar idz_human_list[512] = {0,};
  gchar idz_vehicle_list[512] = {0,};
  gchar idz_animal_list[512] = {0,};

  gchar uxstring_idz_human_list[512] = {0,};
  gchar uxstring_idz_vehicle_list[512] = {0,};
  gchar uxstring_idz_animal_list[512] = {0,};

  gchar striped_idz_human_list[512] = {0,};
  gchar striped_idz_vehicle_list[512] = {0,};
  gchar striped_idz_animal_list[512] = {0,};

  gchar** splited_idz_human_list = NULL;
  gchar** splited_idz_vehicle_list = NULL;
  gchar** splited_idz_animal_list = NULL;

  gchar** splited_tmp_item = NULL;

  gboolean act_value = FALSE;
  gboolean idz_act_value = FALSE;
  gboolean tmp_value = FALSE;
  gboolean human_value = FALSE;
  gboolean vehicle_value = FALSE;
  gboolean animal_value = FALSE;

  DVA_OBJ_COUNTER *obj_cnt;

  for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
    act_value = webra_db_get_boolean("cam.dva.D%d.act", ch);
    idz_act_value = webra_db_get_boolean("cam.dva.D%d.idz.act", ch);

    webra_return_boolean("counter/%d/dlva_act", act_value, ch);
    webra_return_boolean("counter/%d/dlva_idz_act", idz_act_value, ch);

    if( ( strcmp( webra_db_get_string("sys.info.vendor"), "VIDECON" ) == 0 ) && act_value && idz_act_value ) {
      memset(idz_human_list, 0x00, sizeof(idz_human_list));
      memset(idz_vehicle_list, 0x00, sizeof(idz_vehicle_list));
      memset(idz_animal_list, 0x00, sizeof(idz_animal_list));

      memset(striped_idz_human_list, 0x00, sizeof(striped_idz_human_list));
      memset(striped_idz_vehicle_list, 0x00, sizeof(striped_idz_vehicle_list));
      memset(striped_idz_animal_list, 0x00, sizeof(striped_idz_animal_list));

      memset(uxstring_idz_human_list, 0x00, sizeof(uxstring_idz_human_list));
      memset(uxstring_idz_vehicle_list, 0x00, sizeof(uxstring_idz_vehicle_list));
      memset(uxstring_idz_animal_list, 0x00, sizeof(uxstring_idz_animal_list));

      snprintf(idz_human_list, sizeof(idz_human_list), "%s", webra_db_get_string("cam.dva.D%d.idz.human.item_list", ch));
      snprintf(idz_vehicle_list, sizeof(idz_vehicle_list), "%s", webra_db_get_string("cam.dva.D%d.idz.vehicle.item_list", ch));
      snprintf(idz_animal_list, sizeof(idz_animal_list), "%s", webra_db_get_string("cam.dva.D%d.idz.animal.item_list", ch));

      idz_human_item_cnt = dvatext_translate_to_uxstring_db(idz_human_list, uxstring_idz_human_list, sizeof(uxstring_idz_human_list));
      idz_vehicle_item_cnt = dvatext_translate_to_uxstring_db(idz_vehicle_list, uxstring_idz_vehicle_list, sizeof(uxstring_idz_vehicle_list));
      idz_animal_item_cnt = dvatext_translate_to_uxstring_db(idz_animal_list, uxstring_idz_animal_list, sizeof(uxstring_idz_animal_list));

      _strip_square_brackets(uxstring_idz_human_list    ,striped_idz_human_list, sizeof(striped_idz_human_list));    
      _strip_square_brackets(uxstring_idz_vehicle_list  ,striped_idz_vehicle_list, sizeof(striped_idz_vehicle_list));
      _strip_square_brackets(uxstring_idz_animal_list   ,striped_idz_animal_list, sizeof(striped_idz_animal_list));

      splited_idz_human_list  = g_strsplit(striped_idz_human_list, ",", idz_human_item_cnt);
      splited_idz_vehicle_list = g_strsplit(striped_idz_vehicle_list, ",", idz_vehicle_item_cnt);
      splited_idz_animal_list = g_strsplit(striped_idz_animal_list, ",", idz_animal_item_cnt);

      for(index_for_loop=0; index_for_loop<idz_human_item_cnt; index_for_loop++) {
        splited_tmp_item = g_strsplit(splited_idz_human_list[index_for_loop], ":", 2);
        tmp_value = atoi(splited_tmp_item[1]);
        if(tmp_value) human_value = TRUE;
        g_strfreev(splited_tmp_item);
        splited_tmp_item = NULL;
      }

      for(index_for_loop=0; index_for_loop<idz_vehicle_item_cnt; index_for_loop++) {
        splited_tmp_item = g_strsplit(splited_idz_vehicle_list[index_for_loop], ":", 2);
        tmp_value = atoi(splited_tmp_item[1]);
        if(tmp_value) vehicle_value = TRUE;
        g_strfreev(splited_tmp_item);
        splited_tmp_item = NULL;
      }

      for(index_for_loop=0; index_for_loop<idz_animal_item_cnt; index_for_loop++) {
        splited_tmp_item = g_strsplit(splited_idz_animal_list[index_for_loop], ":", 2);
        tmp_value = atoi(splited_tmp_item[1]);
        if(tmp_value) animal_value = TRUE;
        g_strfreev(splited_tmp_item);
        splited_tmp_item = NULL;
      }

      g_strfreev(splited_idz_human_list);
      g_strfreev(splited_idz_vehicle_list);
      g_strfreev(splited_idz_animal_list);
      
      obj_cnt = nf_dva_get_obj_count(ch);
      webra_return_uint("counter/%d/d_color", webra_db_get_uint("cam.dva.D%d.idz.counter.d_color", ch), ch);
      webra_return_boolean("counter/%d/active", webra_db_get_boolean("cam.dva.D%d.idz.counter.active", ch), ch);
      webra_return_boolean("counter/%d/person_act", human_value, ch);
      webra_return_boolean("counter/%d/vehicle_act", vehicle_value, ch);
      webra_return_boolean("counter/%d/animal_act", animal_value, ch);
      webra_return_uint("counter/%d/person", obj_cnt->person, obj_cnt->ch);
      webra_return_uint("counter/%d/vehicle", obj_cnt->vehicle, obj_cnt->ch);
      webra_return_uint("counter/%d/animal", obj_cnt->animal, obj_cnt->ch);
    }

  }

  return ret;
}