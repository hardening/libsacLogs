# libsacLogs 

This libsacLogs project produces a `libSACLog.so` library that is compatible with `safenetauthenticationclient` drivers
but output logs in text format with everything in clear. This way if you set the path where this library is installed in `LD_LIBRARY_PATH`
you can have all the debug logs of the safenetauthenticationclient drivers.

By default logs are output on `stdout`, but if you set a path in the `SAC_LOGS` environment variable they will go to that file.

For instance:

```bash
$ export LD_LIBRARY_PATH=<path where libSACLog.so is installed / built>
$ export SAC_LOGS=/tmp/safenet.log
$ pkcs11-tool --module=/usr/lib/libeToken.so -O
```

And you will have the logs of the proprietary driver in `/tmp/safenet.log`.

