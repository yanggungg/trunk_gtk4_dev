#!/bin/sh

# syslog_manager.sh - DVR 시스템 로그 관리 스크립트
# 이 스크립트는 syslogd를 사용하여 로그를 NAND 또는 HDD에 저장하고,
# 로그 압축, 내보내기, 자동 재시작 등의 관리 기능을 제공합니다.
#
# 작성자: yanggungg
# 버전: 2.6
# 날짜: 2025/08/05
# 의존성 : zip

# --- 색상 정의 ---
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# --- 설정 변수 ---
TARGET_MOUNT_POINT="/mnt/fwup_hdd" # HDD 마운트 포인트
LOG_DIR_NAME="serial_logs"        # 로그 저장 디렉토리 이름
LOG_FILE_NAME="serial.log"        # 로그 파일 이름
ZIP_PASSWORD="6!ZR76.wYYC*8pr8C=5_" # 압축파일 고정 암호

# syslogd 옵션
NAND_LOG_SIZE_KB=1024   # NAND 저장 시 순환 로그 크기 (예: 1MB)
HDD_LOG_SIZE_KB=10240   # HDD 저장 시 순환 로그 크기 (예: 10MB)

NAND_LOG_BACKUP_CNT=3  # NAND 로그 백업 개수
HDD_LOG_BACKUP_CNT=30 # HDD 로그 백업 개수

# --- 함수 정의 ---

# @brief HDD 마운트 여부를 확인합니다.
# @return 0: 마운트됨, 1: 마운트되지 않음
is_hdd_mounted() {
    mount | awk '{print $3}' | grep -q "^${TARGET_MOUNT_POINT}$"
}

# @brief NAND에 저장된 로그를 HDD로 이동시킵니다.
# @param $1: 로그를 이동할 대상 디렉토리 경로
migrate_nand_logs_to_hdd()
{
    local target_dir="$1"

    if [ -d "/var/${LOG_DIR_NAME}" ]; then
        echo -e "${BLUE}[INFO] Moving NAND logs to HDD: ${target_dir}${NC}"
        mv "/var/${LOG_DIR_NAME}"/* "${target_dir}/" 2>/dev/null
        if [ $? -eq 0 ]; then
            echo -e "${GREEN}[SUCCESS] Successfully moved log file to ${target_dir}${NC}"
            echo -e "${BLUE}[INFO] Removing NAND log directory: /var/${LOG_DIR_NAME}${NC}"
            rm -rf "/var/${LOG_DIR_NAME}"
        else
            echo -e "${RED}[ERROR] Failed to move log file to ${target_dir}${NC}"
        fi
    fi
}

# @brief NAND 플래시에 로그 저장을 시작합니다.
start_nand_logging()
{
    if [ ! -d "/var/${LOG_DIR_NAME}" ]; then
        echo -e "${YELLOW}[WARNING] /var/${LOG_DIR_NAME} directory does not exist. Creating...${NC}"
        mkdir -p "/var/${LOG_DIR_NAME}"
        sleep 1
    fi

    echo -e "${BLUE}[INFO] Starting syslogd for NAND logging...${NC}"
    syslogd -O "/var/${LOG_DIR_NAME}/${LOG_FILE_NAME}" -s "${NAND_LOG_SIZE_KB}" -b "${NAND_LOG_BACKUP_CNT}" &
}

# @brief HDD에 로그 저장을 시작합니다.
# @details 날짜와 시간 기반으로 디렉토리를 생성하고, 기존 NAND 로그를 이동시킨 후 syslogd를 시작합니다.
start_hdd_logging()
{
    echo -e "${BLUE}[INFO] Starting HDD logging process...${NC}"

    local current_date current_time date_dir time_dir
    current_date=$(date '+%Y%m%d')
    current_time=$(date '+%H%M%S')
    date_dir="${TARGET_MOUNT_POINT}/${LOG_DIR_NAME}/${current_date}"
    time_dir="${date_dir}/${current_time}"

    mkdir -p "${time_dir}" || { echo -e "${RED}[ERROR] Failed to create ${time_dir}${NC}"; return 1; }

    local retry=0 max_retry=5
    while [ ! -d "${time_dir}" ] && [ $retry -lt $max_retry ]; do
        sleep 1
        retry=$((retry + 1))
    done

    if [ ! -d "${time_dir}" ]; then
        echo -e "${RED}[ERROR] Directory ${time_dir} not created after $max_retry retries.${NC}"
        return 1
    fi

    migrate_nand_logs_to_hdd "${time_dir}"

    echo -e "${BLUE}[INFO] Starting syslogd for HDD logging at ${time_dir}${NC}"
    syslogd -O "${time_dir}/${LOG_FILE_NAME}" -s "${HDD_LOG_SIZE_KB}" -b "${HDD_LOG_BACKUP_CNT}" &
}

# @brief 이전 버전의 로그 디렉토리를 현재 구조에 맞게 이동시킵니다.
migrate_legacy_logs()
{
    # 이전 버전에서 생성된 로그를 보존하기 위한 작업
    if [ -d "/var/log" ]; then
        echo -e "${BLUE}[INFO] Moving legacy /var/log to /mnt/fwup_hdd/${LOG_DIR_NAME}${NC}"
        if [ ! -d "/mnt/fwup_hdd/${LOG_DIR_NAME}" ]; then
            mkdir -p "/mnt/fwup_hdd/${LOG_DIR_NAME}"
        fi
        mv /var/log /mnt/fwup_hdd/${LOG_DIR_NAME}/ 2>/dev/null
    else
        echo -e "${BLUE}[INFO] No /var/log directory found. Skipping move.${NC}"
    fi

    if [ -d "/mnt/fwup_hdd/dvr_logs" ]; then
        echo -e "${BLUE}[INFO] Moving legacy /mnt/fwup_hdd/dvr_logs to /mnt/fwup_hdd/${LOG_DIR_NAME}${NC}"
        if [ ! -d "/mnt/fwup_hdd/${LOG_DIR_NAME}" ]; then
            mkdir -p "/mnt/fwup_hdd/${LOG_DIR_NAME}"
        fi
        mv /mnt/fwup_hdd/dvr_logs /mnt/fwup_hdd/${LOG_DIR_NAME}/ 2>/dev/null
    else
        echo -e "${BLUE}[INFO] No dvr_logs directory found in /mnt/fwup_hdd. Skipping move.${NC}"
    fi
}

# @brief 시스템 로그(syslogd, klogd) 기록을 시작합니다.
# @details HDD 마운트 여부에 따라 로그 저장 위치(NAND 또는 HDD)를 결정합니다.
#          또한 주기적으로 메모리 캐시를 비우는 백그라운드 작업을 시작합니다.
start_log_services()
{
    echo -e "${BLUE}[INFO] Determining log destination...${NC}"

    echo -e "${BLUE}[INFO] Starting klogd...${NC}"
    klogd &

    if is_hdd_mounted; then
        start_hdd_logging
        migrate_legacy_logs
    else
        echo -e "${YELLOW}[WARNING] HDD not mounted. Starting logging to NAND...${NC}"
        start_nand_logging
    fi

    (
        while true; do
            sync
            echo 3 > /proc/sys/vm/drop_caches
            sleep 60
        done
    ) &
}

# @brief 실행 중인 syslogd와 klogd 프로세스를 종료합니다.
stop_log_services()
{
    echo -e "${BLUE}[INFO] Stopping syslog services...${NC}"

    killall syslogd 2>/dev/null
    sleep 1

    killall klogd 2>/dev/null
    sleep 1

    echo -e "${GREEN}[SUCCESS] Services stopped.${NC}"
}

# @brief HDD가 마운트될 때까지 대기하다가, 마운트되면 로그 기록을 HDD로 전환합니다.
watch_and_switch_to_hdd_logging()
{
    while true; do
        if is_hdd_mounted; then
            echo -e "${GREEN}[SUCCESS] HDD is mounted. Switching syslog to HDD...${NC}"
            stop_log_services
            start_hdd_logging
            break
        else
            sleep 5
        fi
    done
}

# @brief 매일 자정에 syslog 서비스를 자동으로 재시작합니다.
schedule_daily_log_restart()
{
    local last_restart_date=""
    while true; do
        local current_date=$(date '+%Y-%m-%d')
        local current_time=$(date '+%H:%M')

        if [ "$current_time" = "00:00" ] && [ "$last_restart_date" != "$current_date" ]; then
            echo -e "${BLUE}[INFO] Performing daily syslog restart...${NC}"
            stop_log_services
            sleep 1
            start_log_services
            last_restart_date="$current_date"
        fi
        sleep 30
    done
}

# @brief HDD의 남은 공간을 확인하고, 부족할 경우 오래된 압축 로그를 삭제합니다.
cleanup_archives_on_low_space() {
    local log_base_dir="${TARGET_MOUNT_POINT}/${LOG_DIR_NAME}"
    local min_free_mb=1024
    local free_mb

    free_mb=$(df -m "${TARGET_MOUNT_POINT}" | awk 'NR==2 {print $4}')
    echo -e "${BLUE}[INFO] Remaining space on ${TARGET_MOUNT_POINT}: ${free_mb}MB${NC}"

    if [ "${free_mb}" -lt "${min_free_mb}" ]; then
        echo -e "${YELLOW}[WARNING] Free space is below ${min_free_mb}MB. Cleaning up old compressed logs...${NC}"

        for old_zip in $(ls -1 "${log_base_dir}"/*.zip 2>/dev/null | sort); do
            echo -e "${BLUE}[INFO] Removing old log archive: ${old_zip}${NC}"
            rm -f "${old_zip}"

            free_mb=$(df -m "${TARGET_MOUNT_POINT}" | awk 'NR==2 {print $4}')
            echo -e "${BLUE}[INFO] Remaining space after deletion: ${free_mb}MB${NC}"

            if [ "${free_mb}" -ge "${min_free_mb}" ]; then
                echo -e "${GREEN}[SUCCESS] Sufficient space available after cleanup.${NC}"
                break
            fi
        done
    else
        echo -e "${BLUE}[INFO] Sufficient space available. No cleanup needed.${NC}"
    fi
}

# @brief 어제 날짜 이전의 로그 디렉토리를 압축합니다.
compress_daily_log_directories() {
    local log_base_dir="${TARGET_MOUNT_POINT}/${LOG_DIR_NAME}"
    local today_date
    today_date=$(date '+%Y%m%d')

    for dir_path in "${log_base_dir}"/*; do
        [ -e "${dir_path}" ] || continue

        if [ -d "${dir_path}" ]; then
            local dir_name
            dir_name="${dir_path##*/}"

            if [ "${dir_name}" = "${today_date}" ]; then
                continue
            fi

            local zip_file="${log_base_dir}/${dir_name}.zip"
            echo -e "${BLUE}[INFO] Compressing log directory: ${dir_path}${NC}"
            zip -r "${zip_file}" "${dir_path}" >/dev/null 2>&1

            if [ $? -eq 0 ]; then
                echo -e "${GREEN}[SUCCESS] Successfully compressed ${dir_path} to ${zip_file}${NC}"
                rm -rf "${dir_path}"
            else
                echo -e "${RED}[ERROR] Failed to compress ${dir_path}${NC}"
            fi
        fi
    done
}

# @brief 매일 정해진 시간에 로그 정리 및 압축 작업을 실행하는 것을 감시합니다.
schedule_daily_log_maintenance() {
    local last_checked_day=""
    while true; do
        local current_time
        current_time=$(date '+%H:%M')
        local current_day
        current_day=$(date '+%Y%m%d')

        if [ "$current_time" = "00:10" ] && [ "$current_day" != "$last_checked_day" ]; then
            echo -e "${BLUE}[INFO] Starting daily log cleanup and compression task...${NC}"
            cleanup_archives_on_low_space
            compress_daily_log_directories
            last_checked_day="$current_day"
        fi
        sleep 30
    done
}

# @brief NAND에 저장된 로그를 USB로 내보냅니다.
# @param $1: USB 마운트 경로
export_logs_from_nand() {
    local usb_mount_point="$1"
    if [ -z "${usb_mount_point}" ]; then
        echo -e "${RED}[ERROR] USB mount point argument is missing.${NC}"
        return 1
    fi

    local nand_log_dir="/var/${LOG_DIR_NAME}"
    if [ ! -d "${nand_log_dir}" ]; then
        echo -e "${BLUE}[INFO] NAND log directory ${nand_log_dir} does not exist. Nothing to export.${NC}"
        return 0
    fi

    if [ ! -d "${usb_mount_point}" ]; then
        echo -e "${RED}[ERROR] USB not mounted at ${usb_mount_point}${NC}"
        return 1
    fi

    local date_time_prefix
    date_time_prefix=$(date '+%Y%m%d_%H%M%S')
    local export_zip_name="${date_time_prefix}_serial_logs.zip"
    local export_zip_path="${usb_mount_point}/${export_zip_name}"

    echo -e "${BLUE}[INFO] Preparing NAND logs for export to ${export_zip_path}...${NC}"
    zip -rj -P "${ZIP_PASSWORD}" "${export_zip_path}" "${nand_log_dir}" >/dev/null 2>&1

    if [ $? -eq 0 ] && [ -f "${export_zip_path}" ]; then
        echo -e "${GREEN}[SUCCESS] NAND Log export completed: ${export_zip_path}${NC}"
    else
        echo -e "${RED}[ERROR] Failed to create NAND export zip file.${NC}"
        return 1
    fi
}

# @brief HDD에 저장된 로그를 USB로 내보냅니다.
# @param $1: USB 마운트 경로
export_logs_from_hdd() {
    local usb_mount_point="$1"
    if [ -z "${usb_mount_point}" ]; then
        echo -e "${RED}[ERROR] USB mount point argument is missing.${NC}"
        return 1
    fi

    local log_dir="${TARGET_MOUNT_POINT}/${LOG_DIR_NAME}"
    local today
    today=$(date '+%Y%m%d')
    local date_time_prefix
    date_time_prefix=$(date '+%Y%m%d_%H%M%S')
    local temp_dir="${TARGET_MOUNT_POINT}/${today}_serial_logs"
    local export_zip_name="${date_time_prefix}_serial_logs.zip"
    local export_zip_path="${usb_mount_point}/${export_zip_name}"

    if [ ! -d "${usb_mount_point}" ]; then
        echo -e "${RED}[ERROR] USB not mounted at ${usb_mount_point}${NC}"
        return 1
    fi

    echo -e "${BLUE}[INFO] Preparing logs for export...${NC}"
    rm -rf "${temp_dir}"
    mkdir -p "${temp_dir}"

    if [ -d "${log_dir}/${today}" ]; then
        echo -e "${BLUE}[INFO] Compressing today's log directory into temp folder...${NC}"
        zip -r "${temp_dir}/${today}.zip" "${log_dir}/${today}" >/dev/null 2>&1
    fi

    echo -e "${BLUE}[INFO] Copying existing log archives to temp folder...${NC}"
    for zip_file in "${log_dir}"/*.zip; do
        [ -f "${zip_file}" ] && cp "${zip_file}" "${temp_dir}/"
    done

    cd "${temp_dir}" || return 1
    echo -e "${BLUE}[INFO] Creating final export bundle on USB: ${export_zip_path}${NC}"
    zip -r -P "${ZIP_PASSWORD}" "${export_zip_path}" . >/dev/null 2>&1

    if [ $? -eq 0 ] && [ -f "${export_zip_path}" ]; then
        echo -e "${GREEN}[SUCCESS] Log export completed: ${export_zip_path}${NC}"
        echo -e "${YELLOW}[CLEANUP] Removing original compressed logs from HDD.${NC}"
        for zip_file in "${log_dir}"/*.zip; do
            [ -f "${zip_file}" ] && rm -f "${zip_file}"
        done
    else
        echo -e "${RED}[ERROR] Failed to create export zip file. Original logs are preserved.${NC}"
    fi

    cd
    echo -e "${YELLOW}[CLEANUP] Removing temporary directory: ${temp_dir}${NC}"
    rm -rf "${temp_dir}"
}

# @brief 로그를 USB로 내보냅니다.
# @details HDD 마운트 여부에 따라 NAND 또는 HDD에서 로그를 내보낼지 결정합니다.
# @param $1: USB 마운트 경로
export_logs_to_usb() {
    local usb_mount_point="$1"

    if [ -z "${usb_mount_point}" ]; then
        echo -e "${RED}[ERROR] USB mount point argument is missing.${NC}"
        return 1
    fi

    if [ ! -d "${usb_mount_point}" ]; then
        echo -e "${RED}[ERROR] USB not mounted at ${usb_mount_point}${NC}"
        return 1
    fi

    if is_hdd_mounted; then
        echo -e "${BLUE}[INFO] HDD is mounted. Exporting logs from HDD...${NC}"
        export_logs_from_hdd "${usb_mount_point}"
    else
        echo -e "${BLUE}[INFO] HDD not mounted. Exporting logs from NAND...${NC}"
        export_logs_from_nand "${usb_mount_point}"
    fi
}

##################################################################
#
# Main script starts here
#
##################################################################

ACTION="$1"

case "${ACTION}" in
    init_syslog)
        echo -e "${BLUE}[MAIN] Initializing and starting syslog services...${NC}"
        stop_log_services # 혹시 모를 이전 프로세스 정리
        sleep 1
        start_log_services
        watch_and_switch_to_hdd_logging &
        schedule_daily_log_restart &
        schedule_daily_log_maintenance &
        echo -e "${GREEN}[MAIN] DVR log manager initialization complete.${NC}"
        ;;
    start_syslog)
        start_log_services
        ;;
    stop_syslog)
        stop_log_services
        ;;
    restart_syslog)
        stop_log_services
        sleep 1
        start_log_services
        ;;
    export_logs)
        USB_DIR="$2"
        if [ -z "${USB_DIR}" ]; then
            echo -e "${RED}Usage: $0 export_logs /path/to/usb${NC}"
            exit 1
        fi
        export_logs_to_usb "${USB_DIR}"
        ;;

    test)
        TEST_FUNCTION="$2"
        if [ "${TEST_FUNCTION}" = "compress" ]; then
            echo -e "${YELLOW}[TEST] Running auto compress test...${NC}"
            compress_daily_log_directories
        elif [ "${TEST_FUNCTION}" = "cleanup" ]; then
            echo -e "${YELLOW}[TEST] Running cleanup test...${NC}"
            cleanup_archives_on_low_space
        elif [ "${TEST_FUNCTION}" = "export_nand" ]; then
            USB_DIR="$3"
            if [ -z "${USB_DIR}" ]; then
                echo -e "${RED}Usage: $0 test export_nand /path/to/usb${NC}"
                exit 1
            fi
            echo -e "${YELLOW}[TEST] Running NAND export test...${NC}"
            export_logs_from_nand "${USB_DIR}"
        elif [ "${TEST_FUNCTION}" = "export_hdd" ]; then
            USB_DIR="$3"
            if [ -z "${USB_DIR}" ]; then
                echo -e "${RED}Usage: $0 test export_hdd /path/to/usb${NC}"
                exit 1
            fi
            echo -e "${YELLOW}[TEST] Running HDD export test...${NC}"
            export_logs_from_hdd "${USB_DIR}"
        elif [ "${TEST_FUNCTION}" = "switch_to_hdd" ]; then
            echo -e "${YELLOW}[TEST] Running syslog switch to HDD test...${NC}"
            watch_and_switch_to_hdd_logging
        elif [ "${TEST_FUNCTION}" = "auto_restart" ]; then
            echo -e "${YELLOW}[TEST] Running auto restart syslog test...${NC}"
            schedule_daily_log_restart
        else
            echo -e "${RED}[ERROR] Unknown test function: ${TEST_FUNCTION}${NC}"
        fi
        ;;
    *)
        echo -e "${RED}$0 error: Unknown action '${ACTION}'${NC}"
        echo -e "${YELLOW}Usage: $0 [init_syslog|start_syslog|stop_syslog|restart_syslog|export_logs]${NC}"
        exit 1
        ;;
esac
