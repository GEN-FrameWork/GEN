package com.gen.wifi;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.net.wifi.WifiNetworkSpecifier;

public class GENWifiConnectorApi29 extends ConnectivityManager.NetworkCallback
{
  private static ConnectivityManager connectivity;
  private static GENWifiConnectorApi29 callback;
  private static boolean available;

  public static boolean Request(Context context, String ssid, String password, int timeoutms)
  {
    if((context == null) || (ssid == null) || (ssid.length() == 0)) return false;

    Release(context);

    WifiNetworkSpecifier.Builder builder = new WifiNetworkSpecifier.Builder();
    builder.setSsid(ssid);

    if((password != null) && (password.length() > 0))
      {
        builder.setWpa2Passphrase(password);
      }

    NetworkRequest request = new NetworkRequest.Builder()
      .addTransportType(NetworkCapabilities.TRANSPORT_WIFI)
      .setNetworkSpecifier(builder.build())
      .build();

    connectivity = (ConnectivityManager)context.getSystemService(Context.CONNECTIVITY_SERVICE);
    if(connectivity == null) return false;

    available = false;
    callback  = new GENWifiConnectorApi29();

    try
      {
        connectivity.requestNetwork(request, callback, timeoutms);
      }
     catch(Exception e)
      {
        Release(context);
        return false;
      }

    return true;
  }

  public static boolean IsAvailable()
  {
    return available;
  }

  public static void Release(Context context)
  {
    if(connectivity != null)
      {
        try
          {
            connectivity.bindProcessToNetwork(null);
          }
         catch(Exception ignored)
          {
          }

        if(callback != null)
          {
            try
              {
                connectivity.unregisterNetworkCallback(callback);
              }
             catch(Exception ignored)
              {
              }
          }
      }

    callback     = null;
    connectivity = null;
    available    = false;
  }

  public void onAvailable(Network network)
  {
    available = true;

    if(connectivity != null)
      {
        connectivity.bindProcessToNetwork(network);
      }

    GENWifiConnector.OnAvailable();
  }

  public void onUnavailable()
  {
    available = false;
    GENWifiConnector.OnUnavailable();
  }

  public void onLost(Network network)
  {
    available = false;

    if(connectivity != null)
      {
        connectivity.bindProcessToNetwork(null);
      }

    GENWifiConnector.OnLost();
  }
}
