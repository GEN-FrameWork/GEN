package com.gen.bluetooth;

import android.bluetooth.BluetoothDevice;
import android.bluetooth.le.ScanCallback;
import android.bluetooth.le.ScanRecord;
import android.bluetooth.le.ScanResult;
import java.util.List;

public class GENBluetoothLEScanCallback extends ScanCallback
{
  public native void OnScanResult(String address, String name, int rssi, byte[] record);

  private void Publish(ScanResult result)
  {
    if(result == null) return;

    BluetoothDevice device = result.getDevice();
    if(device == null) return;

    String name = null;
    try
      {
        name = device.getName();
      }
     catch(Exception ignored)
      {
      }

    ScanRecord record = result.getScanRecord();
    if(((name == null) || (name.length() == 0)) && (record != null))
      {
        name = record.getDeviceName();
      }

    byte[] bytes = null;
    if(record != null) bytes = record.getBytes();

    OnScanResult(device.getAddress(), name, result.getRssi(), bytes);
  }

  public void onScanResult(int callbackType, ScanResult result)
  {
    Publish(result);
  }

  public void onBatchScanResults(List<ScanResult> results)
  {
    if(results == null) return;

    for(int i=0; i<results.size(); i++)
      {
        Publish(results.get(i));
      }
  }
}
