#!/bin/sh

let "CHECKINTERVAL=24*60*60"
echo $CHECKINTERVAL

update()
{
    UPDATE_VERSION_URL="https://ipexpress-update.sequrinet.com/nvr/ipx-hi3535/version.nvr"
    UPDATE_BINARY_URL="https://ipexpress-update.sequrinet.com/nvr/ipx-hi3535/pds.nvr"
    OLD_VERSION_FILE="/NFDVR/pds/version"
    NEW_VERSION_FILE="/NFDVR/pds/version.up"
    ODL_BINARY_FILE="/NFDVR/pds/pds"
    NEW_BINARY_FILE="/NFDVR/pds/pds.up"
    UPDATE_VERSION_FILE="/NFDVR/pds/version.tmp"
    UPDATE_BINARY_FILE="/NFDVR/pds/pds.tmp"

    #wget new version file
    #wget -O $NEW_VERSION_FILE $UPDATE_VERSION_URL
    /NFDVR/pds/curl -L -k $UPDATE_VERSION_URL -o $NEW_VERSION_FILE

    if [ -e $OLD_VERSION_FILE ] && [ -e $NEW_VERSION_FILE ]
    then
        . $OLD_VERSION_FILE
        old_version=$VERSION
        . $NEW_VERSION_FILE
        new_version=$VERSION
        if [ ${old_version} \< ${new_version} ]
        then
            new_version_md5sum=$MD5SUM
            echo old $old_version
            echo new $new_version
            echo new $new_version_md5sum
        else
            return 0
        fi
    else
        return 0
    fi

    #wget new binary file
    #wget -O $NEW_BINARY_FILE $UPDATE_BINARY_URL
    /NFDVR/pds/curl -L -k $UPDATE_BINARY_URL -o $NEW_BINARY_FILE

    if [ -e $NEW_BINEARY_FILE ]
    then
        new_binary_md5sum=`md5sum /NFDVR/pds/pds.up`
        echo $new_binary_md5sum
    else
        return 0;
    fi

    echo version md5sum length ${#new_version_md5sum}
    echo version md5sum length $new_version_md5sum
    echo binary md5sum length ${#new_binary_md5sum}
    echo binary md5sum length $new_binary_md5sum

    if [ ${#new_version_md5sum} -lt 32 ] || [ ${#new_binary_md5sum} -lt 32 ]
    then
        echo md5sum error
        return 0
    fi

    if [ ${new_version_md5sum:0:32} == ${new_binary_md5sum:0:32} ]
    then
        echo version md5sum equal binary
        chmod +x $NEW_BINARY_FILE
        mv -f $NEW_VERSION_FILE $UPDATE_VERSION_FILE
        mv -f $NEW_BINARY_FILE $UPDATE_BINARY_FILE
    fi

    return 1
}

PDS_ENABLE="/tmp/pds_enable"

if [ -f $PDS_ENABLE ]
then
    while [ true ]
    do
        update
        if [ $? -eq 1 ]
        then
            echo killall pds
            killall pds
        fi

        sleep $CHECKINTERVAL
    done
else
    sleep 60
fi
