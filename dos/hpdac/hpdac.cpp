#include <stdio.h>
#include <serialib.h>
#include <windows.h>

/**
 // 101 MUX
 VCC3  1
 VCC   2
 VREF  8
 RB1  13
 RB2  14
 RB3  15

 V_MUX    101
 V_COMM   105
 V_DC_SUP 106
 I_DC_SUP 110

 V_LINE1  111
 V_LINE2  112

 */

void  read(serialib & src, int maxtm = 500 )
{
    char tmp[256] ;
    char * p= tmp ;
    int i ;

    i= src.readChar( p, maxtm ) ;
    if ( 1 != i ) {
      if ( i ) {
        printf("Nor fir %d\n", i ) ;
      }
      return ;
    }
    p ++ ;

    while ( 1 == ( i= src.readChar( p, 50 ))) {
      p ++ ;
    }
    *p = 0 ;
    printf( "MSG: %s.\n", tmp ) ;
}

void  init_hp( serialib & src )
{
    src.writeString( "SYST:REM\n" ) ;
    src.writeString( "*CLS\n" ) ;
    src.writeString( "*RST\n" ) ;
    src.writeString( "*IDN?\n" ) ;  read( src ) ;

    Sleep( 500) ;
}

void  conf_hp( serialib & src )
{
    src.writeString( "CONF:VOLT:DC AUTO,DEF,(@101:110)\n" ) ;  read( src, 50 ) ;
    src.writeString( "CONF:VOLT:AC AUTO,DEF,(@111:112)\n" ) ;  read( src, 50 ) ;
}

void  setdio( serialib & src, int bit )
{
    int mask = 1 << bit ;
    char tmp[256] ;

    src.writeString( "SOUR:DIG:DATA:BYTE 0, (@201)\n" ) ;  read( src, 50 ) ;
    snprintf( tmp, sizeof( tmp ), "SOUR:DIG:DATA:BYTE %d, (@202)\n", mask ) ;
    src.writeString( tmp ) ;  read( src, 50 ) ;

    printf( "IO: %02x\n", mask ) ;
    // src.writeString( "SOUR:DIG:DATA:WORD? (@201)\n" ) ;  read( src ) ;
}

void  scan_hp( serialib & src )
{
    src.writeString( "ROUT:SCAN (@102,101,105,106,110)\n" ) ;  read( src, 50 ) ;
    src.writeString( "READ?\n" ) ;
    read( src, 2000 ) ;
    read( src, 1000 ) ;
    read( src, 1000 ) ;
    read( src, 1000 ) ;
    read( src, 1000 ) ;
}

int main()
{
    serialib   tty ;

    tty.openDevice("COM7", 9600) ;
    if ( ! tty.isDeviceOpen() )
    {
        puts("No serbo\n") ;
        exit (1) ;
    }

    init_hp( tty ) ;
    conf_hp( tty ) ;
    setdio( tty, 0 ) ;

    scan_hp( tty ) ;

    return 0 ;
}
