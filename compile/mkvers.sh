if [ -f vn ]; then
	expr `cat vn` + 1 > vn
else
	echo 0 > vn
fi
if [ -z "$USER" ]; then
       USER=`whoami`
fi
HOST=`hostname`
HOST=`echo $HOST | cut -d. -f1`
VN=`cat vn`
echo "(Demand Paging Engine) #$VN ("$USER"@"$HOST") "`date` > version
