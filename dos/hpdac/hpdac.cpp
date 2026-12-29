#include <stdio.h>
#include <serialib.h>
#include <windows.h>

/**
 HP34970A
 Slot 1: 34901A 20 channel mux
 Slot 2: 34907A 16 channel digital IO

 VM_CONTROL   101   // eMUX_Control1
     VCC3  1
     VCC   2
     VREF  8
         VNEG   11
         VPOS   12
         VAPOS   0
         VANEG   3
         SVREF   4
         VREFH   5
         VDRV    9
     RB1  13
     RB2  14
     RB3  15

 VM_BOOST     108   // eMUX_Boost
         VQ8G   14
         VQ9G   15

 VM_DC        109   // eMUX_DC
         G2     13
         G3     12
         G4     11
         G5     10
         VDCL    8
         VPS     9

    // direct
 V_COMM       105
 V_DC_SUP     106
 V_RECT       107
 I_DC_SUP     110

 V_LINE1      111
 V_LINE2      112

 */

static int  s_muxv = 0 ;
static const char * s_chan[]= { "VA_pos", "Vcc3", "Vcc", "VA_neg",
                                "SV_ref", "Vref_h", "", "",
                                "Vref", "Vdrv", "", "Vneg",
                                "Vpos", "RB1", "RB2", "RB3",
                              } ;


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

    src.writeString( "SOUR:DIG:DATA:BYTE 192, (@201)\n" ) ;  read( src, 50 ) ;
    snprintf( tmp, sizeof( tmp ), "SOUR:DIG:DATA:BYTE %d, (@202)\n", 0xff & ( ~ mask ) ) ;
    src.writeString( tmp ) ;  read( src, 50 ) ;

    printf( "IO: %02x\n", mask ) ;
    // src.writeString( "SOUR:DIG:DATA:WORD? (@201)\n" ) ;  read( src ) ;
}

void  cmddox( serialib & src, int val )
{
    char tmp[256] ;
    snprintf( tmp, sizeof( tmp ), "SOUR:DIG:DATA:BYTE %d, (@201)\n", val ) ;
    src.writeString( tmp ) ;  read( src, 100 ) ;
}

void  setmux( serialib & src, int mxcmd )
{
    cmddox( src, 0xc0 | s_muxv ) ;                // disable VMUX_ENA
    cmddox( src, 0xc0 | mxcmd ) ;                 // switch channel, disabled
    cmddox( src, 0x40 | ( mxcmd & ( ~0x80 ))) ;   // enable
    s_muxv= mxcmd ;
}

void  scan_dc( serialib & src )
{
    src.writeString( "CONF:VOLT:DC AUTO,DEF,(@101:110)\n" ) ;  read( src, 50 ) ;
    src.writeString( "ROUT:SCAN (101,105,106,110)\n" ) ;  read( src, 50 ) ;
    src.writeString( "READ?\n" ) ;
    printf("READ Mux, Vcomm, Vdc, Idc\n") ;
    read( src, 2000 ) ;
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

void  scan_ux( serialib & src, int node )
{
    src.writeString( "CONF:VOLT:DC AUTO,DEF,(@101:110)\n" ) ;  read( src, 50 ) ;
    setmux( src, node ) ;

    printf("Measure %s\n", s_chan[ node ] ) ;
    src.writeString( "MEAS:VOLT:DC? (@101)\n" ) ;
    read( src, 2000 ) ;
}

void  cmdline( int n, char ** s, int & zport, bool & zinit, int & zenable, int & zscan, int & zmux, bool & zverb )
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
            case 'm':
                n --, s ++ ;  if ( ! n ) {  return ; }
                if ( isdigit( ** s )) {
                    zmux= atoi( *s ) ;
                }
                    else { puts( "huh?  -m" ) ;  exit( 1) ; }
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
    int   measure = -1 ;

    cmdline( N, S, commport, init, enable, scanning, measure, verbose ) ;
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
    if ( measure != -1 ) {
        scan_ux( tty, measure ) ;
    }

    return 0 ;
}
