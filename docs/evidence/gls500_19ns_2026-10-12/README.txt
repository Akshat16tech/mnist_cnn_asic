progress: cat /home/ak_4682/scratch/s1454/sub0.csv /home/ak_4682/scratch/s1454/sub1.csv /home/ak_4682/scratch/s1454/sub2.csv 2>/dev/null | grep -c .   (500 when finished)
alive:    P=$(cat /home/ak_4682/scratch/s1454/sid); ps -o pid,etime -p $P
resume after a stop (CSV rows are kept, finished images are skipped):
          setsid nohup bash /home/ak_4682/scratch/s1454/run.sh >> /home/ak_4682/scratch/s1454/run.log 2>&1 < /dev/null &   (run.sh writes its own pid to sid)
