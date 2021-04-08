#!/bin/sh

name="gmap-mod-self"

case $1 in
    start)
            $name &
        ;;
    stop)
        killall $name
        ;;
    boot)
	    sleep 10
	    $name &
	;;
    shutdown)
	killall $name
	;;
esac

