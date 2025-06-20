import random
import time

# KP coords
pos_lat = 5131.35360
pos_long = 15.46267

with open("/tmp/gps_data_pipe", "w") as pipe:
    while True:
        pos_lat += random.randint(-1, 1) / 100
        pos_long += random.randint(-1, 1) / 100
        pipe.write(f"$GPGGA,154457.00.000,{pos_lat},N,{pos_long},W,2,07,1.1,144.0,M,-2.2,M,4.8,0000*60\n")
        pipe.flush()
        time.sleep(0.1)
