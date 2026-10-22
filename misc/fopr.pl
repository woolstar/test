#!/usr/bin/perl

use v5.36 ;
use strict ;
use warnings ;

use File::Path qw( make_path ) ;
use File::Basename qw( basename ) ;

my $prog= basename( $0 ) ;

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
	opendir my $dh, $dir or die "$prog: cannot opendir $dir: $!" ;
	my $n= 0 ;
	while ( my $e= readdir( $dh ) )
	{
		next if $e eq '.' or $e eq '..' ;
		++ $n if -f "$dir/$e" ;
	}
	closedir $dh ;
	$n
}

sub sample ( $dest, $count, $source )
{
	make_path( $dest ) unless -d $dest ;
	system "( cd $dest ; samp.pl $count $source )"
		and die "$prog: $samp failed for $dest" ;
}

sub process ( $dest, $count, $source )
{
	my $min= min_for( $count ) ;
	my $have= count_files( $dest ) ;

	if ( $have == 0 )
	{
		say "$dest: empty, filling with $count from $source" ;
		sample( $dest, $count, $source ) ;
	}
	elsif ( $have < $min )
	{
		say "$dest: $have files, topping off with $min from $source" ;
		sample( $dest, $min, $source ) ;
	}
	else
	{
		say "$dest: ok ($have files)" ;
	}
}

for my $item ( @track )
{
	my $dest= $item->{ dest } ;
	my $count= $item->{ count } // 12 ;
	my $source= "../$item->{ source }/" ;

	process( $dest, $count, $source ) ;
}
