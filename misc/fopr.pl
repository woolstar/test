#!/usr/bin/perl -s

use v5.36 ;
use vars qw($n) ;
use strict ;
use warnings ;

my @track=
(
        { source => '_bj', dest => 'ur', count => 16 ),
        { source => '_bu', dest => 'uv' },
        { source => '_h' , dest => 'wk'},
        { source => '_he', dest => 'wka'},
        { source => '_hx', dest => 'wkx', count => 16 },
) ;

sub min_for ( $count ) { $count >= 16 ? 4 : 2 }

sub count_files ( $dir )
{
    return 0 unless -d $dir ;
    opendir my $dh, $dir or return ;
    my $n= 0 ;
    while ( my $e= readdir( $dh ) )
    {
            next if $e eq '.' or $e eq '..' ;
            ++ $n if -f "$dir/$e" ;
    }
    closedir $dh ;
    $n
}

sub sample ( $src, $dest, $count )
{
    say "( cd $src ; samp.pl $count ../$dest )" and return if $n ;
    system "( cd $src ; samp.pl $count ../$dest )" and die "failed for $dest" ;
}

sub process ( $source, $dest, $count )
{
    $count //= 12 ;
    my $min= min_for( $count ) ;
    my $have= count_files( $dest ) ;

    say "$dest: $have $count $min" if $n ;

    if ( $have == 0 ) { sample( $source, $dest, $count ) ; }
      elsif ( $have < $min ) { sample( $source, $dest, $min ) ; }
}

process( @{$_}{ 'source', 'dest', 'count' } ) for ( @track ) ;

