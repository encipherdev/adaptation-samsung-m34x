#!/bin/sh
for i in $(seq 1 30); do
    lxc-info -n android -s 2>/dev/null | grep -q RUNNING && break
    sleep 1
done
chmod 0666 /dev/gnss_ipc 2>/dev/null || true
lxc-attach -n android -- sh -c '
    setprop service.bootanim.exit 1 || true
    setprop init.svc.bootanim stopped 2>/dev/null || true
    chmod 0666 /dev/gnss_ipc 2>/dev/null || true
    chown -R gps:system /data/vendor/gps 2>/dev/null || true
    stop gpsd 2>/dev/null || true
    rm -f /data/vendor/gps/gnssd.pid
    start gpsd || true
    killall vendor.samsung.hardware.gnss@2.1-service 2>/dev/null || true
'
exit 0
