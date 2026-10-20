#!/bin/sh
# Usage: tests/run.sh ./roomsched
set -u
bin=${1:-./roomsched}
fail=0
check() {  # check <name> <input lines> <expected substring>
    out=$(printf "$2" | "$bin")
    case $out in
        *"$3"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$3' in: $out"; fail=1 ;;
    esac
}
check rooms    'ROOMS\n'                            'OK 1 Borealis'
check book     'BOOK 0 3 standup\n'                 'OK room 0 slot 3'
check show     'BOOK 0 3 standup\nSHOW 0\n'         'OK 0 Aurora: slot 3 standup'
check empty    'SHOW 2\n'                           'OK 2 Cascade: empty'
check free     'BOOK 1 0 x\nFREE 1\n'               'OK 1 Borealis: 1 2 3'
check taken    'BOOK 0 1 a\nBOOK 0 1 b\n'           'ERR slot taken'
check cancel   'BOOK 0 1 a\nCANCEL 0 1\nSHOW 0\n'   'OK 0 Aurora: empty'
check badroom  'BOOK 9 1 a\n'                       'ERR room 0-5'
check badslot  'BOOK 0 12 a\n'                      'ERR room 0-5'
check negroom  'BOOK -1 1 a\n'                      'ERR room 0-5'
check longname 'BOOK 0 1 aaaaaaaaaaaaaaaaaaaaaaaaaaa\n' 'ERR name too long'
check import   'IMPORT 2,4,review\nSHOW 2\n'        'OK 2 Cascade: slot 4 review'
check impbad   'IMPORT 9,4,x\n'                     'ERR no such room'
check impshort 'IMPORT 2\n'                         'ERR usage: IMPORT'
check quit     'QUIT\n'                             'OK bye'
exit $fail
