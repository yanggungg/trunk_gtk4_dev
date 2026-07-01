#!/bin/sh
###########################################################################

SSL="/usr/bin/openssl"
ODIR="/NFDVR/webra/conf"
CFILE="/NFDVR/webra/conf/openssl.cnf"         # temp file
FILE_NAME="sslcertification.pem"
KEYSIZE="2048"                # 1024 bit

if [ ! -x $SSL ]; then
  echo "$SSL error"
  exit
fi
if [ ! -x $ODIR ]; then
  echo "$ODIR error"
  exit
fi

  CN="KR"
  SOPN="Default"
  LN="Default"
  ON="Default"
  OUN="Default"
  CNAME="Default"
  FNAME="Default"
  MAIL="Default@Default.Default"
  DAYS="3650"

  ######################
  # config file generate
  echo "[ req ]
  default_bits            = $KEYSIZE
  # default_keyfile       =
  distinguished_name      = req_distinguished_name
  attributes              = req_attributes

  [ req_distinguished_name ]
  countryName                  = Country Name (2 letter code)
  stateOrProvinceName          = State or Province Name (full name)
  localityName                 = Locality Name (eg, city)
  organizationName             = Organization Name (eg, company)
  organizationalUnitName       = Organizational Unit Name (eg, section)
  commonName                   = Common Name (eg, YOUR name)
  emailAddress                 = Email Address

  countryName_value            = $CN
  stateOrProvinceName_value    = $SOPN
  localityName_value           = $LN
  organizationName_value       = $ON
  organizationalUnitName_value = $OUN
  commonName_value             = $CNAME
  emailAddress_value           = $MAIL

  [ req_attributes ]
  challengePassword            = A challenge password
  unstructuredName             = An optional company name

  challengePassword_value      =                  # omit
  unstructuredName_value       =                  # omit
  " > $CFILE

$SSL req -new -x509 -keyout $ODIR/$FILE_NAME -out $ODIR/$FILE_NAME -days 7300 -nodes -config $CFILE
chmod 555 $ODIR/$FILE_NAME
