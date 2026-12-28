package com.gen.bluetooth;

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.os.Build;

public class GENBluetoothDiscoveryReceiver extends BroadcastReceiver
{
  public static native void OnDeviceFound(String address, String name, int rssi);
  public static native void OnDiscoveryFinished();

  public static GENBluetoothDiscoveryReceiver Register(Context context)
  {
    if(context == null) return null;

    GENBluetoothDiscoveryReceiver receiver = new GENBluetoothDiscoveryReceiver();
    IntentFilter filter = new IntentFilter();

    filter.addAction(BluetoothDevice.ACTION_FOUND);
    filter.addAction(BluetoothAdapter.ACTION_DISCOVERY_FINISHED);

    if(Build.VERSION.SDK_INT >= 33)
      {
        context.registerReceiver(receiver, filter, Context.RECEIVER_NOT_EXPORTED);
      }
     else
      {
        context.registerReceiver(receiver, filter);
      }

    return receiver;
  }

  public static void Unregister(Context context, GENBluetoothDiscoveryReceiver receiver)
  {
    if((context == null) || (receiver == null)) return;

    try
      {
        context.unregisterReceiver(receiver);
      }
     catch(Exception ignored)
      {
      }
  }

  public void onReceive(Context context, Intent intent)
  {
    if(intent == null) return;

    String action = intent.getAction();
    if(action == null) return;

    if(BluetoothDevice.ACTION_FOUND.equals(action))
      {
        BluetoothDevice device = intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE);
        if(device == null) return;

        String name = null;
        try
          {
            name = device.getName();
          }
         catch(Exception ignored)
          {
          }

        int rssi = intent.getShortExtra(BluetoothDevice.EXTRA_RSSI, Short.MIN_VALUE);
        OnDeviceFound(device.getAddress(), name, rssi);
      }
     else if(BluetoothAdapter.ACTION_DISCOVERY_FINISHED.equals(action))
      {
        OnDiscoveryFinished();
      }
  }
}
