listen               443;
#ssl_certificate      /tmp/webra/sslcertification.pem;
#ssl_certificate_key  /tmp/webra/sslcertification.pem;

ssl_certificate      /NFDVR/webra/conf/sslcertification.pem;
ssl_certificate_key  /NFDVR/webra/conf/sslcertification.pem;

# error code 497 is error that receiving http request through ssl port
# redirect to https 
# error_page 497 https://$host:$server_port$request_uri;

ssl_protocols TLSv1.2;
ssl_ciphers "ECDHE-ECDSA-AES256-GCM-SHA384:ECDHE-RSA-AES256-GCM-SHA384:ECDHE-ECDSA-CHACHA20-POLY1305:ECDHE-RSA-CHACHA20-POLY1305:DHE-RSA-AES256-GCM-SHA384";

