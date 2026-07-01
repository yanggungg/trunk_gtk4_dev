location /onvif/ {
  #proxy_pass   http://unix:/tmp/lighttpd.socket;
  proxy_pass   http://127.0.0.1:1004;
  proxy_set_header Host      $host;
  proxy_set_header X-Real-IP $remote_addr;
}