local upload = require "resty.upload"
local cjson = require "cjson"

local upload_dir = "/tmp/webra-tmp"
local dcv_dir1 = "/NFDVR/webra/htdocs/.well-known"
local dcv_dir2 = "/NFDVR/webra/htdocs/.well-known/pki-validation"
local nac_ca_dir =  "/NFDVR/data/IPKI/tmp_nac/ca"
local nac_client_dir =  "/NFDVR/data/IPKI/tmp_nac/client"
local nac_client_key_dir =  "/NFDVR/data/IPKI/tmp_nac/client_key"
local nac_tmp_dir = "/NFDVR/data/IPKI/tmp_nac"

local chunk_size = 4096
local form, err = upload:new(chunk_size)
if not form then
  ngx.log(ngx.ERR, "failed to new upload: ", err)
  ngx.exit(500)
end

function trim1(s)
  return (s:gsub("^%s*(.-)%s*$", "%1"))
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

local function check_file_extension(filename, type)
  local ext = string.match(filename, "%.(%w+)$")
  if ext then
    ext = string.lower(ext)
    if type == "private" or type == "public" or 
      type == "nac_ca" or type == "nac_client" or type == "nac_client_key" then
      if ext == "crt" or ext == "key" or ext == "pem" then
        return true
      end
    elseif type == "dcv" then
      if ext == "txt" then
        return true
      end
    end
    return false
  end
  return false
end

local function check_filename(filename)
  local pattern = "[\\/:*?\"<>;| %s]"
  local match = string.match(filename, pattern)

  return not match
end

local function set_error(filename)
  local response = {
    status = 500,
    body = "Error: upload error"
  }
  ngx.say(cjson.encode(response))
  return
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
      if not check_filename(file_name) then
        ngx.log(ngx.ERR, "invalid file name ", file_name)
        set_error(file_name)
        return
      end

      if string.find(res[2], 'name="private"') then
        if check_file_extension(file_name, "private") then
          file_name = "private.key"
          file_path = upload_dir .. "/" .. file_name
        else
          set_error(file_name)
          return
        end
      elseif string.find(res[2], 'name="public"') then
        if check_file_extension(file_name, "public") then
          file_name = "public.key"
          file_path = upload_dir .. "/" .. file_name
        else
          set_error(file_name)
          return
        end
      elseif string.find(res[2], 'name="dcv"') then
        if check_file_extension(file_name, "dcv") then
          os.execute("mkdir " .. dcv_dir1)
          os.execute("mkdir " .. dcv_dir2)
          file_path = dcv_dir2 .. "/" .. file_name
        else
          set_error(file_name)
          return
        end
      elseif string.find(res[2], 'name="nac_ca"') then
        if check_file_extension(file_name, "nac_ca") then
          os.execute("mkdir " .. nac_tmp_dir)
          os.execute("mkdir " .. nac_ca_dir)
          file_path = nac_ca_dir .. "/" .. file_name
        else
          set_error(file_name)
          return
        end
      elseif string.find(res[2], 'name="nac_client"') then
        if check_file_extension(file_name, "nac_client") then
          os.execute("mkdir " .. nac_tmp_dir)
          os.execute("mkdir " .. nac_client_dir)
          file_path = nac_client_dir .. "/" .. file_name
        else
          set_error(file_name)
          return
        end
      elseif string.find(res[2], 'name="nac_client_key"') then
        if check_file_extension(file_name, "nac_client_key") then
          os.execute("mkdir " .. nac_tmp_dir)
          os.execute("mkdir " .. nac_client_key_dir)
          file_path = nac_client_key_dir .. "/" .. file_name
        else
          set_error(file_name)
          return
        end
      else
        file_name = "uploaded_fw.nbn"
        file_path = upload_dir .. "/" .. file_name
      end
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

ngx.say(cjson.encode(file_list))

