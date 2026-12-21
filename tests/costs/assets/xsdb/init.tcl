# Resets the PYNQ-Z2 and initializes its PS through the hw_server already
# running on this machine, then leaves Cortex-A9 #0 halted for GDB (port 3000).
# Run from the root of the project: xsdb assets/xsdb/init.tcl
#
# ps7_init.tcl is the one of obdh-asw-pynqz2. The tests of costs use no
# peripheral of the programmable logic, so no bitstream is loaded.

connect -url tcp:localhost:3121
targets -set -nocase -filter {name =~ "APU*"}
rst -system
after 1000
targets -set -nocase -filter {name =~ "APU*"}
source assets/xsdb/ps7_init.tcl
ps7_init
ps7_post_config
targets -set -nocase -filter {name =~ "*A9*#0"}
catch {stop}
puts [targets]
disconnect
