package com.gen.wifi;

import android.content.Context;
import android.os.Build;

public class GENWifiConnector
{
  public static native void OnAvailable();
  public static native void OnUnavailable();
  public static native void OnLost();

  public static boolean Request(Context context, String ssid, String password, int timeoutms)
  {
    if(Build.VERSION.SDK_INT < 29) return false;

    return RequestApi29(context, ssid, password, timeoutms);
  }

  public static boolean IsAvailable()
  {
    if(Build.VERSION.SDK_INT < 29) return false;

    return IsAvailableApi29();
  }

  public static void Release(Context context)
  {
    if(Build.VERSION.SDK_INT < 29) return;

    ReleaseApi29(context);
  }

  private static boolean RequestApi29(Context context, String ssid, String password, int timeoutms)
  {
    return GENWifiConnectorApi29.Request(context, ssid, password, timeoutms);
  }

  private static boolean IsAvailableApi29()
  {
    return GENWifiConnectorApi29.IsAvailable();
  }

  private static void ReleaseApi29(Context context)
  {
    GENWifiConnectorApi29.Release(context);
  }
}
