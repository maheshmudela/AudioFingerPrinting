#!/bin/bash
a=1
b=
filePath=${PWD}
#filename=${filePath}/9xjalwa/2019-12-19/
filename=${filePath}/9x_channel/
#p1-1576698032-0417.ts
filename2=.ts
filename3=*
#filename3=_finger
#https://tecadmin.net/get-current-date-and-time-in-bash/ 
 
#variable=AA 
#i=1 
 
#while [ i -le 30 ]; do 
#  echo ${variable}_${i} 
#  let i=i+1 
#done 

#cat segment1_0_av.ts segment2_0_av.ts segment3_0_av.ts > all.ts
#ffmpeg -i all.ts -acodec copy -vcodec copy all.mp4
#echo ${filePath}/9xjalwa/2019-12-19/* 

file=${filename}${filename3}${b}${filename2}
cat $file>all.ts 
ffmpeg -i all.ts -acodec copy -vcodec copy all.mp4	


echo "now moveing next"
currentDate=`date`
echo $currentDate 

#while true
#	do
		
	#echo $filename 
	#echo $filename2 
	#file=${filename}${a}${filename3}${filename2} 
	#file=${filename}${filename3}${b}${filename2}
	#cat $file 
        #ffmpeg -i all.ts -acodec copy -vcodec copy all.mp4	
	a=`expr $a + 1` 
	#./FPAnalysis_test ${file} y.yml mpeg20 &>abc.txt
 
	sleep 10 
#done
