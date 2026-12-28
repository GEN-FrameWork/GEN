package com.gen.wifi;

import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.net.wifi.WifiManager;
import android.os.Build;

public class GENWifiScanReceiver extends BroadcastReceiver
{
  public static native void OnScanResultsAvailable();

  public static GENWifiScanReceiver Register(Context context)
  {
    if(context == null) return null;

    GENWifiScanReceiver receiver = new GENWifiScanReceiver();
    IntentFilter filter = new IntentFilter();

    filter.addAction(WifiManager.SCAN_RESULTS_AVAILABLE_ACTION);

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

  public static void Unregister(Context context, GENWifiScanReceiver receiver)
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

    if(WifiManager.SCAN_RESULTS_AVAILABLE_ACTION.equals(action))
      {
        OnScanResultsAvailable();
      }
  }
}
