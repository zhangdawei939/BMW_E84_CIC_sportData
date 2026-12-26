#!/bin/ksh
set -eu
root=/mnt/logistics/e84-campaign
state="$root/mnt/hbdebug/e84_dash"
backup="$root/mnt/hbdebug/e84_dash_backup"
plugins="$root/mnt/EFS_RO/Hmi/data/ro/Plugins"
nor="$plugins/RDL"
pkg=/proc/boot/e84-stage
mount -uw /mnt/logistics || { echo 'E84-CAMPAIGN remount failed'; exit 30; }
assert_stock() {
    cmp "$pkg/PIM.manifest" "$plugins/PIM/PIM.manifest"
    cmp "$pkg/PIM.manifest" /usr/Hmi/data/ro/Plugins/PIM/PIM.manifest
    echo E84-CAMPAIGN original-PIM-byte-match
}
install_file() {
    test ! -e "$2" && test ! -L "$2"
    cp "$1" "$2.tmp"
    chmod "$3" "$2.tmp"
    mv "$2.tmp" "$2"
    cmp "$1" "$2"
}
case "$1" in
    seed)
        test ! -e "$root"
        mkdir "$root" "$root/mnt" "$root/mnt/hbdebug"
        mkdir "$root/mnt/EFS_RO" "$root/mnt/EFS_RO/Hmi" "$root/mnt/EFS_RO/Hmi/data"
        mkdir "$root/mnt/EFS_RO/Hmi/data/ro" "$plugins" "$plugins/PIM"
        cp "$pkg/PIM.manifest" "$plugins/PIM/PIM.manifest"
        assert_stock
        test ! -e "$nor"
        ;;
    install)
        test ! -e "$backup" && test ! -e "$state" && test ! -e "$nor"
        assert_stock
        mkdir "$state" "$backup" "$nor"
        install_file "$pkg/e84_f1_core" "$state/e84_f1_core" 0755
        install_file "$pkg/dash.conf" "$state/dash.conf" 0644
        install_file "$pkg/e84-launch.ksh" "$state/watchdog_boot.sh" 0755
        install_file "$pkg/plugin.xml" "$nor/plugin.xml" 0644
        {
            echo MANIFEST_VERSION=2
            echo HAD_PREEXISTING_NOR=0
            echo HAD_PREEXISTING_HDD=0
            echo NOR_SHIM_NAME=plugin.xml
        } > "$backup/install.manifest.tmp"
        mv "$backup/install.manifest.tmp" "$backup/install.manifest"
        ;;
    drive)
        /bin/ksh "$state/watchdog_boot.sh" --frames 255
        echo 'E84-GUEST native instrument exit=0'
        test ! -e "$state/boot_try.lock" && test ! -e "$state/disabled.flag"
        assert_stock
        ;;
    crash)
        /bin/ksh "$state/watchdog_boot.sh" --frames 255 &
        pid=$!
        /bin/waitfor "$state/boot_try.lock" 3
        IFS= read -r boot_lock < "$state/boot_try.lock"
        test "$boot_lock" = 1
        sync
        kill -KILL "$pid"
        rc=0
        wait "$pid" || rc=$?
        echo "E84-CAMPAIGN wait-status=$rc"
        test "$rc" -eq 137
        IFS= read -r boot_lock < "$state/boot_try.lock"
        test "$boot_lock" = 1 && test ! -e "$state/disabled.flag"
        echo "E84-CAMPAIGN injected-crash rc=$rc lock=1"
        ;;
    trip)
        IFS= read -r boot_lock < "$state/boot_try.lock"
        test "$boot_lock" = 1
        rc=0
        /bin/ksh "$state/watchdog_boot.sh" --frames 1 || rc=$?
        test "$rc" -eq 2
        IFS= read -r flag < "$state/disabled.flag"
        test "$flag" = TRIPPED_BY_BOOT_GUARD
        test ! -e "$state/boot_try.lock"
        echo "E84-CAMPAIGN watchdog-tripped launch-rc=$rc"
        ;;
    rollback)
        IFS= read -r flag < "$state/disabled.flag"
        test "$flag" = TRIPPED_BY_BOOT_GUARD
        rc=0
        /bin/ksh "$state/watchdog_boot.sh" --frames 1 || rc=$?
        test "$rc" -eq 2
        /bin/ksh "$pkg/e84-rollback.ksh" --sim-root "$root"
        /bin/ksh "$pkg/e84-rollback.ksh" --sim-root "$root"
        test ! -e "$state/e84_f1_core" && test ! -e "$nor/plugin.xml"
        test ! -e "$backup/install.manifest" && test ! -e "$state/disabled.flag"
        assert_stock
        ;;
    verify)
        test ! -e "$state" && test ! -e "$nor" && test ! -e "$backup"
        assert_stock
        ;;
    *) exit 64 ;;
esac
sync
echo "E84-CAMPAIGN DONE $1"
