local upload = require "resty.upload"
local cjson = require "cjson"

local upload_dir = "/tmp/webra-tmp"

local chunk_size = 4096
local form, err = upload:new(chunk_size)
if not form then
  ngx.log(ngx.ERR, "failed to new upload: ", err)
  ngx.exit(ngx.HTTP_INTERNAL_SERVER_ERROR)
end

function trim1(s)
  return (s:gsub("^%s*(.-)%s*$", "%1"))
end

local function reboot()
  ngx.log(ngx.ERR, "trying to reboot")
  ngx.sleep(1)
  local res = ngx.location.capture(
  "/cgi-bin/reboot.cgi?api=reboot",
  { method = ngx.HTTP_POST })
end

local function my_get_file_name( res )
  if res[2] and string.find(res[2], 'filename') then
    local filename = string.match(res[2], 'filename="(.*)"')
    if filename then
      filename = trim1(filename)
      if not(filename == "") then
        return filename
      else
        return
      end
    end
  end
end

local file
local file_list = {}
local file_index = 0

-- form:set_timeout(1000) -- 1 sec

while true do
  local file_path
  local typ, res, err = form:read()

  if not typ then
    ngx.say("failed to read: ", err)
    return
  end

  if typ == "header" then
    local file_name = my_get_file_name(res)
    if file_name then
      file_path = upload_dir .. "/" .. file_name
      file_list["file" .. file_index] = file_path
      file_index = file_index + 1

      file = io.open(file_path, "w+")
      if not file then
        ngx.log(ngx.ERR, "failed to open file ", file_name)
        response_errmsg = "<h3>ERROR writing file " .. file_name .. "</h3>"
        return writeout_uplpage()
      end
    end
  elseif typ == "body" then
    if file then
      file:write(res)
    end
  elseif typ == "part_end" then
    if file then
      file:close()
    end
    file = nil
  elseif typ == "eof" then
    break
  else
    -- do nothing
  end
end

--res = ngx.location.capture(
--'/cgi-bin/webra.fcgi?system/management/firmware_scm',
--{body = '{"firmware" : {"filepath" : path}}'}
--)

ngx.log(ngx.ERR, cjson.encode(file_list))

local fw_file_path_to_use = "/tmp/webra-tmp/fwup.bin"
local fw_file_flag_uploaded = "/tmp/webra-tmp/fwup_uploaded"

if file_index > 0 then
  local uploaded_fw_file_path = file_list["file0"]

  os.rename ( uploaded_fw_file_path, fw_file_path_to_use )

  res = ngx.location.capture(
    "/upgrade-legacy2",
    {body = '{"firmware": {"filepath" : "'..fw_file_path_to_use..'"}}'}
  )

  val = cjson.decode(res.body)

  local upgrade_error = false
  local upgrade_completed = false

  ngx.log(ngx.ERR, "scm_res=" .. res.body)

  upgrade_error = (val["data"]["firmware"]["status"] == -1)

  if upgrade_error then
    -- return error
    ngx.flush(true)
    ngx.header.content_type = 'text/plain';
    ngx.status = ngx.HTTP_OK

    ngx.print("return_code=0x00000002\r\n")
    ngx.print("return_message=WEBSVR_ERR_RET_INTERNAL\r\n")
    ngx.print("request=accepted\r\n")

    ngx.eof()
  else
  end
  ngx.log(ngx.ERR, "scm_res=" .. res.body)


  res = ngx.location.capture(
  "/upgrade-legacy3")

  val = cjson.decode(res.body)
  ngx.log(ngx.ERR, "val=" .. res.body )

  upgrade_error = (val["data"]["check"]["state"] == 1)

  upgrade_completed = ( val["data"]["check"]["type"] == 7 or upgrade_error)

  ngx.sleep(1)
  

  if upgrade_error then
    -- return error
    ngx.flush(true)
    ngx.header.content_type = 'text/plain';
    ngx.status = ngx.HTTP_OK

    ngx.print("return_code=0x00000002\r\n")
    ngx.print("return_message=WEBSVR_ERR_RET_INTERNAL\r\n")
    ngx.print("request=accepted\r\n")

    ngx.eof()

    ngx.thread.spawn(reboot)
  else
    -- return success
    ngx.flush(true)
    ngx.header.content_type = 'text/plain';
    ngx.status = ngx.HTTP_OK

    ngx.print("return_code=0x00000000\r\n")
    ngx.print("return_message=WEBSVR_ERR_RET_SUCCESS\r\n")
    ngx.print("request=accepted\r\n")

    ngx.eof()

    ngx.thread.spawn(reboot)
  end
else
  ngx.exit(ngx.HTTP_METHOD_NOT_IMPLEMENTED)
end


