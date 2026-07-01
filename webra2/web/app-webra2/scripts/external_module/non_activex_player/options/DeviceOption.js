let deviceData = null

export default class DeviceOption{
  type
  model
  mac
  maxChannel

  constructor( 
    type = "ITX",
    model = "DEVICE_MODEL",
    mac = "00:00:00:00", 
    maxChannel = 16
  ){
    this.type = type
    this.model = model
    this.mac = mac
    this.maxChannel = maxChannel
  }
}

export const setDeviceData = ( data ) => { 
  deviceData = data
}

export const getDeviceData = () => {
  return deviceData
}