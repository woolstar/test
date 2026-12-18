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

void  setdio( serialib & src, int mask )
{
    char tmp[256] ;

    src.writeString( "SOUR:DIG:DATA:BYTE 0, (@201)\n" ) ;  read( src, 50 ) ;
    snprintf( tmp, sizeof( tmp ), "SOUR:DIG:DATA:BYTE %d, (@202)\n", mask ) ;
    src.writeString( tmp ) ;  read( src, 50 ) ;

    printf( "IO: %02x\n", mask ) ;
    // src.writeString( "SOUR:DIG:DATA:WORD? (@201)\n" ) ;  read( src ) ;
}

void  scan_dc( serialib & src )
{
    src.writeString( "CONF:VOLT:DC AUTO,DEF,(@101:110)\n" ) ;  read( src, 50 ) ;
    src.writeString( "ROUT:SCAN (@102,101,105,106,110)\n" ) ;  read( src, 50 ) ;
    src.writeString( "READ?\n" ) ;
    printf("READ Vcc, Vcc3, Vcomm, Vdc, Idc\n") ;
    read( src, 2000 ) ;
    read( src, 1000 ) ;
    read( src, 1000 ) ;
    read( src, 1000 ) ;
    read( src, 1000 ) ;
}

void  scan_ac( serialib & src )
{
    src.writeString( "CONF:VOLT:AC AUTO,DEF,(@111:112)\n" ) ;  read( src, 50 ) ;
    src.writeString( "ROUT:SCAN (@111,112)\n" ) ;  read( src, 50 ) ;
    src.writeString( "READ?\n" ) ;
    printf("READ V line1, V line2\n") ;
    read( src, 8000 ) ;
    read( src, 6000 ) ;
}

void  cmdline( int n, char ** s, int & zport, bool & zinit, int & zenable, int & zscan, bool & zverb )
{
    int tmpi ;

    n --, s ++ ;
    while ( n && (** s == '-' ))
    {
        switch ( (*s)[1] )
        {
            case 'c':
                n --, s ++ ;  if ( ! n ) {  return ; }
                tmpi= atoi( *s ) ;
                if ( tmpi ) {
                    zport= tmpi ;
                }
                    else { puts( "huh?  -c" ) ;  exit( 1) ; }
                break ;
            case 'i':
                zinit= true ;
                break ;
            case 'e':
                n --, s ++ ;  if ( ! n ) {  return ; }
                tmpi= atoi( *s ) ;
                if ( tmpi ) {
                    zenable= tmpi ;
                }
                    else { puts( "huh?  -e" ) ;  exit( 1) ; }
                break ;
            case 's':
                n --, s ++ ;  if ( ! n ) {  return ; }
                switch ( ** s )
                {
                    case 'a': zscan= 2 ; break ;
                    case 'd': zscan= 1 ; break ;
                    default:
                        puts( "huh?  -s" ) ;
                        exit( 1) ;
                }
                break ;
            case 'v':
                zverb= true ;
                break ;
            default:
                puts("huh?  options -c <port> -i -e <1:2:3> -s <dc:ac> -v") ;
                exit( 1) ;
        }
        n --, s ++ ;
    }
}

int main(int N, char ** S)
{
    serialib   tty ;
    char  tmpstr[256] ;
    int commport= 7 ;
    bool  init= false ;
    bool  verbose= true ;
    int  enable = 0 ;
    int  scanning = 0 ;

    cmdline( N, S, commport, init, enable, scanning, verbose ) ;
    snprintf( tmpstr, sizeof(tmpstr), "COM%d", commport ) ;

    tty.openDevice(tmpstr, 9600) ;
    if ( ! tty.isDeviceOpen() )
    {
        fprintf(stderr, "No serbo %s\n", tmpstr) ;
        exit( 1) ;
    }

    if ( verbose ) {
        printf("op %s %d %d\n",
            (init) ? "init" : "",
            enable,
            scanning
        ) ;
    }

    if ( init ) { init_hp( tty ) ; }
    int mask= 0 ;
    if ( enable ) { mask= (1 << ( enable -1 )) ; }
    if ( init || enable ) {
        setdio( tty, mask ) ;
    }

    if ( scanning ) {
        if ( 1 == scanning ) { scan_dc( tty ) ; }
        if ( 2 == scanning ) { scan_ac( tty ) ; }
    }

    return 0 ;
}
