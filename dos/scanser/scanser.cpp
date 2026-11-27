#include <windows.h>
#include <vector>
#include <stdio.h>

using namespace std ;

using  ul=unsigned long;

vector<ul> get_serial(void)
{
    unsigned long  n ;
    vector<ul>  ports ;

    if (( ERROR_MORE_DATA != GetCommPorts( nullptr, 0, & n ) ) || ! n )
    {
        fprintf( stderr, "No ports.\n" ) ;
        return ports ;
    }

    ports.resize( n ) ;
    if ( ERROR_SUCCESS != GetCommPorts( ports.data(), n, & n ) ) {
        perror("failed") ;
        ports.clear() ;
    }

    return ports ;
}

int main()
{
   auto ports= get_serial() ;

   for ( auto i : ports ) {
     printf( "  COM%d\n", i ) ;
   }
}
