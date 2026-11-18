# Memory calibration of the Nexys A7, run in a GRMON session of its own
# before each load (common/run_test.sh). The delays are reset first: a scan
# alone can settle on the edge of the working window, and the memory then
# reads 0.
ddr2delay reset
ddr2delay scan
quit
