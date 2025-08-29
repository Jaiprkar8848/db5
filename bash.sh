
output_file="solution.txt"
echo "M,time(in m:ss)" > $output_file
N=10000
for M in {1..2}
do
    g++ -DN=$N -DM=$M Prob1.cpp -o output 
    /usr/bin/time -v "%e" ./output <input.txt 2> temp.txt
    time_in_seconds=$(grep "Elapsed (wall clock) time" temp.txt | awk '{print $8}')       
    echo "$M, $time_in_seconds" >> $output_file
done
