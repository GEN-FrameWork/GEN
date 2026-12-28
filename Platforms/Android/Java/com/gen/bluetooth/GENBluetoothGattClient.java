package com.gen.bluetooth;

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothGatt;
import android.bluetooth.BluetoothGattCallback;
import android.bluetooth.BluetoothGattCharacteristic;
import android.bluetooth.BluetoothGattDescriptor;
import android.bluetooth.BluetoothGattService;
import android.bluetooth.BluetoothProfile;
import android.content.Context;
import android.os.Build;
import java.util.ArrayList;
import java.util.List;
import java.util.UUID;

public class GENBluetoothGattClient extends BluetoothGattCallback
{
  private static final UUID CCCD = UUID.fromString("00002902-0000-1000-8000-00805f9b34fb");

  private BluetoothGatt gatt;
  private BluetoothGattCharacteristic characteristic;

  private volatile int connectionState = BluetoothProfile.STATE_DISCONNECTED;
  private volatile boolean servicesReady = false;
  private volatile boolean opDone = false;
  private volatile int lastStatus = BluetoothGatt.GATT_FAILURE;
  private volatile byte[] lastValue = null;

  private final List<byte[]> notifyQueue = new ArrayList<byte[]>();

  private static String NormalizeUUID(String value)
  {
    if(value == null) return null;

    String text = value.trim();
    if(text.length() == 4)
      {
        text = "0000" + text + "-0000-1000-8000-00805f9b34fb";
      }
     else if(text.length() == 8)
      {
        text = text + "-0000-1000-8000-00805f9b34fb";
      }
     else if((text.length() == 32) && (text.indexOf('-') < 0))
      {
        text = text.substring(0, 8) + "-" + text.substring(8, 12) + "-" + text.substring(12, 16) + "-" + text.substring(16, 20) + "-" + text.substring(20);
      }

    return text;
  }

  public boolean connect(Context context, BluetoothAdapter adapter, String mac)
  {
    if((context == null) || (adapter == null) || (mac == null) || (mac.length() == 0)) return false;

    BluetoothDevice device;
    try
      {
        device = adapter.getRemoteDevice(mac);
      }
     catch(Exception ignored)
      {
        return false;
      }

    close();

    connectionState = BluetoothProfile.STATE_CONNECTING;
    servicesReady   = false;
    opDone          = false;
    lastStatus      = BluetoothGatt.GATT_FAILURE;
    lastValue       = null;

    if(Build.VERSION.SDK_INT >= 23)
      {
        gatt = device.connectGatt(context, false, this, BluetoothDevice.TRANSPORT_LE);
      }
     else
      {
        gatt = device.connectGatt(context, false, this);
      }

    return gatt != null;
  }

  public boolean discoverServices()
  {
    if(gatt == null) return false;

    servicesReady = false;
    opDone        = false;

    return gatt.discoverServices();
  }

  public boolean findCharacteristic(String serviceUuid, String characteristicUuid)
  {
    characteristic = null;
    if((gatt == null) || (characteristicUuid == null) || (characteristicUuid.length() == 0)) return false;

    UUID characteristicId;
    try
      {
        characteristicId = UUID.fromString(NormalizeUUID(characteristicUuid));
      }
     catch(Exception ignored)
      {
        return false;
      }

    if((serviceUuid != null) && (serviceUuid.length() > 0))
      {
        try
          {
            BluetoothGattService service = gatt.getService(UUID.fromString(NormalizeUUID(serviceUuid)));
            if(service == null) return false;

            characteristic = service.getCharacteristic(characteristicId);
            return characteristic != null;
          }
         catch(Exception ignored)
          {
            return false;
          }
      }

    List<BluetoothGattService> services = gatt.getServices();
    if(services == null) return false;

    for(int i=0; i<services.size(); i++)
      {
        BluetoothGattCharacteristic found = services.get(i).getCharacteristic(characteristicId);
        if(found != null)
          {
            characteristic = found;
            return true;
          }
      }

    return false;
  }

  public int getProperties()
  {
    if(characteristic == null) return 0;

    return characteristic.getProperties();
  }

  public int getConnectionState()
  {
    return connectionState;
  }

  public boolean isServicesReady()
  {
    return servicesReady;
  }

  public boolean isOpDone()
  {
    return opDone;
  }

  public int getLastStatus()
  {
    return lastStatus;
  }

  public byte[] getLastValue()
  {
    return lastValue;
  }

  public synchronized byte[] pollNotify()
  {
    if(notifyQueue.isEmpty()) return null;

    return notifyQueue.remove(0);
  }

  public boolean enableNotify(boolean indicate)
  {
    if((gatt == null) || (characteristic == null)) return false;
    if(!gatt.setCharacteristicNotification(characteristic, true)) return false;

    BluetoothGattDescriptor descriptor = characteristic.getDescriptor(CCCD);
    if(descriptor == null) return false;

    byte[] value = indicate ? BluetoothGattDescriptor.ENABLE_INDICATION_VALUE : BluetoothGattDescriptor.ENABLE_NOTIFICATION_VALUE;

    opDone = false;

    if(Build.VERSION.SDK_INT >= 33)
      {
        int status = gatt.writeDescriptor(descriptor, value);
        return status == BluetoothGatt.GATT_SUCCESS;
      }

    descriptor.setValue(value);
    return gatt.writeDescriptor(descriptor);
  }

  public boolean readCharacteristic()
  {
    if((gatt == null) || (characteristic == null)) return false;

    opDone    = false;
    lastValue = null;

    return gatt.readCharacteristic(characteristic);
  }

  public boolean writeCharacteristic(byte[] value)
  {
    if((gatt == null) || (characteristic == null) || (value == null)) return false;

    int properties = characteristic.getProperties();
    int writeType  = ((properties & BluetoothGattCharacteristic.PROPERTY_WRITE_NO_RESPONSE) != 0) ? BluetoothGattCharacteristic.WRITE_TYPE_NO_RESPONSE : BluetoothGattCharacteristic.WRITE_TYPE_DEFAULT;

    opDone = false;

    if(Build.VERSION.SDK_INT >= 33)
      {
        int status = gatt.writeCharacteristic(characteristic, value, writeType);
        return status == BluetoothGatt.GATT_SUCCESS;
      }

    characteristic.setWriteType(writeType);
    characteristic.setValue(value);
    return gatt.writeCharacteristic(characteristic);
  }

  public void close()
  {
    if(gatt != null)
      {
        try
          {
            gatt.disconnect();
          }
         catch(Exception ignored)
          {
          }

        try
          {
            gatt.close();
          }
         catch(Exception ignored)
          {
          }

        gatt = null;
      }

    characteristic  = null;
    connectionState = BluetoothProfile.STATE_DISCONNECTED;

    synchronized(this)
      {
        notifyQueue.clear();
      }
  }

  private synchronized void pushNotify(byte[] value)
  {
    if(value == null) return;

    notifyQueue.add(value);
  }

  public void onConnectionStateChange(BluetoothGatt gatt, int status, int newState)
  {
    connectionState = newState;
    lastStatus      = status;
    opDone          = true;
  }

  public void onServicesDiscovered(BluetoothGatt gatt, int status)
  {
    lastStatus    = status;
    servicesReady = (status == BluetoothGatt.GATT_SUCCESS);
    opDone        = true;
  }

  public void onCharacteristicRead(BluetoothGatt gatt, BluetoothGattCharacteristic characteristic, int status)
  {
    lastStatus = status;
    lastValue  = (characteristic != null) ? characteristic.getValue() : null;
    opDone     = true;
  }

  public void onCharacteristicRead(BluetoothGatt gatt, BluetoothGattCharacteristic characteristic, byte[] value, int status)
  {
    lastStatus = status;
    lastValue  = value;
    opDone     = true;
  }

  public void onCharacteristicWrite(BluetoothGatt gatt, BluetoothGattCharacteristic characteristic, int status)
  {
    lastStatus = status;
    opDone     = true;
  }

  public void onDescriptorWrite(BluetoothGatt gatt, BluetoothGattDescriptor descriptor, int status)
  {
    lastStatus = status;
    opDone     = true;
  }

  public void onCharacteristicChanged(BluetoothGatt gatt, BluetoothGattCharacteristic characteristic)
  {
    if(characteristic != null) pushNotify(characteristic.getValue());
  }

  public void onCharacteristicChanged(BluetoothGatt gatt, BluetoothGattCharacteristic characteristic, byte[] value)
  {
    pushNotify(value);
  }
}
