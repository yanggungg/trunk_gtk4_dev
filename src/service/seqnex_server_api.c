#include "curl_manager.h"
#include <jansson.h>
#include "nf_util_jpeg.h"
#include "nf_action.h"

#include <stdarg.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define KEEP_ALIVE_INTERVAL_SEC 15

#define CA_CERT_PATH "/usr/ssl/certs/cacert.pem"
#define CA_CERT_URL "https://curl.se/ca/cacert.pem"

#define BASE_URL "http://mapi.seqnex.com/api"
#define EVENT_URL BASE_URL "/events"

#define API_KEY "Apikey: a3BzYXBpa2V5Omtwc0BrcHNAKUAh"

// =================================================================
// Logging (self-contained; toggle via seqnex_log_set_level)
// =================================================================
typedef enum {
    SEQNEX_LOG_LEVEL_NONE = 0,
    SEQNEX_LOG_LEVEL_ERROR,
    SEQNEX_LOG_LEVEL_WARN,
    SEQNEX_LOG_LEVEL_INFO,
    SEQNEX_LOG_LEVEL_DEBUG
} seqnex_log_level;

static seqnex_log_level g_seqnex_log_level = SEQNEX_LOG_LEVEL_WARN;

void seqnex_log_set_level(int level) {
    g_seqnex_log_level = (seqnex_log_level)level;
}

static void seqnex_log(seqnex_log_level level, const char* file, int line, const char* format, ...) {
    if (level > g_seqnex_log_level) return;

    const char* level_str = "UNKNOWN";
    switch (level) {
        case SEQNEX_LOG_LEVEL_ERROR: level_str = "ERROR"; break;
        case SEQNEX_LOG_LEVEL_WARN:  level_str = "WARN "; break;
        case SEQNEX_LOG_LEVEL_INFO:  level_str = "INFO "; break;
        case SEQNEX_LOG_LEVEL_DEBUG: level_str = "DEBUG"; break;
        default: break;
    }

    char timestamp[32];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);

    va_list args;
    va_start(args, format);
    printf("[%s][SEQNEX][%s][%s:%d] ", timestamp, level_str, file, line);
    vprintf(format, args);
    va_end(args);
}

#define SEQNEX_LOG_E(fmt, ...) seqnex_log(SEQNEX_LOG_LEVEL_ERROR, __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define SEQNEX_LOG_W(fmt, ...) seqnex_log(SEQNEX_LOG_LEVEL_WARN,  __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define SEQNEX_LOG_I(fmt, ...) seqnex_log(SEQNEX_LOG_LEVEL_INFO,  __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define SEQNEX_LOG_D(fmt, ...) seqnex_log(SEQNEX_LOG_LEVEL_DEBUG, __FILE__, __LINE__, fmt, ##__VA_ARGS__)

char* reform_event_data(gint ch, const char *event_type, const char *ai_obj, gint64 timestamp, gchar *push_msg) {
	gboolean push_act = TRUE;
	
	char timestamp_str[32] = {0};
	snprintf(timestamp_str, sizeof(timestamp_str), "%ld", timestamp);

	json_t *jobj = json_object();

	json_error_t error;
	json_t *push_msg_json = json_loads(push_msg, 0, &error);

	json_object_set_new(jobj, "device_name", json_string(nf_sysdb_get_str_nocopy("sys.info.sysid")));
	json_object_set_new(jobj, "MAC",          json_string(nf_sysdb_get_str_nocopy("sys.info.mac")));
	json_object_set_new(jobj, "event_type",   json_string(event_type));
	json_object_set_new(jobj, "object",       json_string(ai_obj));
	json_object_set_new(jobj, "ch",           json_integer(ch));
	json_object_set_new(jobj, "timestamp",    json_string(timestamp_str));
	json_object_set_new(jobj, "push",         json_string(push_act ? "1" : "0"));

	if (push_msg_json) {
		json_object_set_new(jobj, "push_msg", push_msg_json); 
	} else {
		json_object_set_new(jobj, "push_msg", json_string(push_msg));
	}

	char *json_data = json_dumps(jobj, 0);
	json_decref(jobj);
	return json_data;
}

gboolean seqnex_api_send(gint ch, gchar *event_type, gchar *ai_obj, gint64 timestamp, gchar *contents) {
    CURL *curl;
    CURLcode res;
	
	initialize_global_curl();

    curl = curl_easy_init();

	struct curl_httppost *form = NULL;
	struct curl_httppost *last = NULL;
	struct curl_slist *headers = NULL;

	char *json_data = reform_event_data(ch, event_type, ai_obj, timestamp, contents);

	if (json_data == NULL) {
		SEQNEX_LOG_E("Error: Failed to create JSON data\n");
		return FALSE;
	}

	char THUMBNAIL_PATH[256] = {0};
	gboolean snapshot_success = FALSE;

	// Send snapshot only for AI or MOTION events
	if (strncmp(event_type, "AI", 2) == 0 || strcmp(event_type, "MOTION") == 0 || strcmp(event_type, "ALARM") == 0) {
		snprintf(THUMBNAIL_PATH, sizeof(THUMBNAIL_PATH), "/tmp/seqnex_evt_%d_%ld.jpg", ch, timestamp);
		
		NF_JPEG_MAN_SNAPSHOT *jpeg_snapshot = NULL;
		gint retry_cnt = 30;

		// get snapshot
		while (retry_cnt-- > 0 && !snapshot_success) {
			nf_jpeg_man_request_snapshot(ch, NF_SECOND_SIZE, NF_JPEC_REQUEST_TIME);
			
			if (nf_jpeg_man_check_snapshot(ch, NF_SECOND_SIZE, NF_JPEC_JPEG_CHECK_TIME)) {
				if (!nf_jpeg_man_get_snapshot(ch, NF_SECOND_SIZE, &jpeg_snapshot)) {
					break;
				}

				if (jpeg_snapshot->data_size <= 0) {
					SEQNEX_LOG_W("%s snapshot data size failed[%d]\n", __FUNCTION__, jpeg_snapshot->data_size);
					nf_jpeg_man_free_snapshot(jpeg_snapshot);
					jpeg_snapshot = NULL;
					break;
				}

				FILE *file = fopen(THUMBNAIL_PATH, "wb");
				if (file) {
					fwrite(jpeg_snapshot->data, 1, jpeg_snapshot->data_size, file);
					fclose(file);
				} else {
					SEQNEX_LOG_W("Error saving snapshot to file\n");
					nf_jpeg_man_free_snapshot(jpeg_snapshot);
					jpeg_snapshot = NULL;
					break;
				}
				
				if (curl_formadd(&form, &last, 
								CURLFORM_COPYNAME, "image", 
								CURLFORM_FILE, THUMBNAIL_PATH,
								CURLFORM_CONTENTTYPE, "image/jpeg",
								CURLFORM_END) != 0) {
					SEQNEX_LOG_W("Error adding form for image\n");
				}

				if (jpeg_snapshot) {
					nf_jpeg_man_free_snapshot(jpeg_snapshot);
					jpeg_snapshot = NULL;
				}
				
				snapshot_success = TRUE;
			} else {
				g_usleep(41000);
			}
		}

		if (!snapshot_success) {
			SEQNEX_LOG_D("get jpeg fail!! %s\n", __FUNCTION__);
		}
	}

	curl_formadd(&form,
				&last,
				CURLFORM_COPYNAME, "json",
				CURLFORM_COPYCONTENTS, json_data,
				CURLFORM_CONTENTTYPE, "application/json; charset=utf-8",
				CURLFORM_END);

	// debugging option
	// curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

	curl_easy_setopt(curl, CURLOPT_URL, EVENT_URL);
    curl_easy_setopt(curl, CURLOPT_CAINFO, CA_CERT_PATH);
	curl_easy_setopt(curl, CURLOPT_HTTPPOST, form);

	headers = curl_slist_append(headers, API_KEY);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
	curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
	
	res = curl_easy_perform(curl);

	if (res != CURLE_OK) {
		SEQNEX_LOG_W("curl_easy_perform() failed for %s: %s\n", EVENT_URL, curl_easy_strerror(res));
	} else {
		SEQNEX_LOG_D("Successfully sent to URL: %s\n", EVENT_URL);
	}

	curl_easy_cleanup(curl);
	free(json_data);
	json_data = NULL;
	curl_slist_free_all(headers);
	curl_formfree(form);

	if (snapshot_success) {
		if (remove(THUMBNAIL_PATH) == 0) {
			SEQNEX_LOG_D("Successfully deleted snapshot file: %s\n", THUMBNAIL_PATH);
		} else {
			SEQNEX_LOG_W("Error deleting snapshot file: %s\n", strerror(errno));
		}
	}
	
    return TRUE;
}

static void* _keep_alive_thread_func(void *param) {
	CURL *curl;
	struct curl_slist *headers = NULL;

	initialize_global_curl();

	curl = curl_easy_init();
	if (!curl) {
		SEQNEX_LOG_E("Error: Failed to initialize CURL\n");
		return NULL;
	}

	headers = curl_slist_append(headers, "accept: */*");
	headers = curl_slist_append(headers, "accept-language: en-US");
	headers = curl_slist_append(headers, API_KEY);

	// debugging
	// curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

	curl_easy_setopt(curl, CURLOPT_CAINFO, CA_CERT_PATH);
	curl_easy_setopt(curl, CURLOPT_POST, 1L);
	curl_easy_setopt(curl, CURLOPT_POSTFIELDS, "");
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5L);
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 3L);
	curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);

	char *mac = nf_sysdb_get_str_nocopy("sys.info.mac");
	char *encoded_mac = NULL;
	if (mac) {
		encoded_mac = curl_easy_escape(curl, mac, 0);
	}

	char request_url[512] = {0};
	if (encoded_mac) {
		snprintf(request_url, sizeof(request_url), "%s/devices/%s/status?status=true", BASE_URL, encoded_mac);
		curl_free(encoded_mac);
	} else {
		snprintf(request_url, sizeof(request_url), "%s/devices/%s/status?status=true", BASE_URL, mac ? mac : "");
	}
	
	curl_easy_setopt(curl, CURLOPT_URL, request_url);

	while ( TRUE ) {
		CURLcode res = curl_easy_perform(curl);
		if (res != CURLE_OK) {
			SEQNEX_LOG_D("curl_easy_perform() failed for %s: %s\n", request_url, curl_easy_strerror(res));
		} else {
			SEQNEX_LOG_D("Successfully sent to URL: %s\n", request_url);
		}

		sleep(KEEP_ALIVE_INTERVAL_SEC);
	}

	curl_slist_free_all(headers);
	curl_easy_cleanup(curl);
	return NULL;
}

void keep_alive_seqnex_init()
{
	pthread_t thread;

    SEQNEX_LOG_I("%s START !!!\n", __FUNCTION__);
    
    pthread_create(&thread, NULL, _keep_alive_thread_func, NULL);
}