
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>
#include <ctype.h>

int main()
{
int serial_port = open("/dev/ttyUSB0", O_RDWR);

if(serial_port == -1)
{
perror("open /dev/ttyUSB0");
return -1;
}

struct termios tty;

if(tcgetattr(serial_port, &tty) != 0)
{
perror("tcgetattr");
close(serial_port);
return -1;
}

tty.c_cflag &= ~PARENB;
tty.c_cflag &= ~CSTOPB;
tty.c_cflag &= ~CSIZE;
tty.c_cflag |= CS8;
tty.c_cflag &= ~CRTSCTS;
tty.c_cflag |= CREAD | CLOCAL;

tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ECHONL | ISIG);

tty.c_iflag &= ~(IXON | IXOFF | IXANY);
tty.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP |
INLCR | IGNCR | ICRNL);

tty.c_oflag &= ~OPOST;

tty.c_cc[VTIME] = 0;
tty.c_cc[VMIN] = 1;

cfsetispeed(&tty, B9600);
cfsetospeed(&tty, B9600);

if(tcsetattr(serial_port, TCSANOW, &tty) != 0)
{
perror("tcsetattr");
close(serial_port);
return -1;
}

char read_buf[512];
char line[256];
char ch;

int index = 0;
int line_index = 0;

printf("RFID Attendance System Started\n");

while(1)
{
int n=read(serial_port, &ch, 1);
if(n < 0)
{
if(errno == EINTR)
continue;
perror("Read error");
break;
}
if(n==0)continue;
// Receive characters
if(ch != '\n' && ch != '\r')
{
if(line_index < sizeof(line) - 1)
{
line[line_index++] = ch;
}
else
{
line_index = 0;
index = 0;
}
continue;
}
// End of line
line[line_index] = '\0';
line_index = 0;
if(line[0]=='\0')
continue;
// Wait for complete message
if(strcmp(line, "#END")==0)
{
read_buf[index] = '\0';
char read1[13] = "";
char a[100];
char name[100];
int day, month, year;
int hour, minute, second;
int c = 0;
// Extract RFID ID
if(sscanf(read_buf, "%12[0-9A-Fa-f]", read1) != 1 ||strlen(read1) != 12)
{
printf("Invalid RFID data\n");
index = 0;
continue;
}
// Extract date and time
if(sscanf(read_buf,"%12[0-9A-Fa-f] %99[0-9/] %d:%d:%d",read1, a,&hour, &minute, &second) != 5)
{
printf("Invalid date and time\n");
index = 0;
continue;
}
if(sscanf(a, "%d/%d/%d",&day, &month, &year) != 3)
{
printf("Invalid date\n");
index = 0;
continue;
}
if(day<1 || day>31 ||month<1 || month>12 ||hour<0 || hour>23 ||minute<0 || minute > 59 ||second < 0 || second > 59){
printf("Invalid date and time\n");
index = 0;
continue;
}

sprintf(a,"%02d/%02d/%04d %02d:%02d:%02d",day, month, year,hour, minute, second);
printf("Received RFID Data: %s %s\n",read1, a);
// Open employee database
char s1[150];

FILE *fp = fopen("data.txt", "r");
if(fp==NULL)
{
perror("data.txt");
index = 0;
continue;
}
int found = 0;
// Search RFID ID
while(fgets(s1, sizeof(s1), fp))
{
char id[20];

if(sscanf(s1, "%19s", id) != 1)
continue;

if(strcmp(id, read1) == 0)
{
// Extract employee name
char *p = s1 + strlen(id);
while(*p == ' ' || *p == '\t')
p++;
p[strcspn(p, "\r\n")] = '\0';
if(strlen(p) >= sizeof(name))
continue;
strcpy(name, p);
found = 1;
break;
}
}

fclose(fp);

// RFID not registered
if(found == 0)
{
printf("RFID ID Not Found: %s\n", read1);

index = 0;
continue;
}
printf("Employee Name: %s\n", name);

// Open attendance file
char s2[200];
char file_id[20];

FILE *fd = fopen("employ", "a+");

if(fd == NULL)
{
perror("employ");

index = 0;
continue;
}

rewind(fd);
//count previous attendance records
while(fgets(s2, sizeof(s2), fd))
{
char *p=strstr(s2, " ID ");
if(p !=0)
{
if(sscanf(p+4, "%19s", file_id)==1)
{
if(strcmp(file_id, read1)==0)
c++;
}
}
}

//even count = IN & odd count = OUT
if(c % 2 == 0)
{
fprintf(fd,"name=%s IN TIME %s ID %s\n",name, a, read1);
printf("%s IN TIME %s\n", name, a);
}
else
{
fprintf(fd,"name=%s OUT TIME %s ID %s\n",name, a, read1);
printf("%s OUT TIME %s\n", name, a);
}

fclose(fd);
index=0;//reset message buffer
}
else{ //store only the first line & ignore other Keil messages
if(index==0){
int len=strlen(line);
if(len<sizeof(read_buf)-1)
{
strcpy(read_buf,line);
index=len;
}
}
}
}
close(serial_port);
return 0;
}
