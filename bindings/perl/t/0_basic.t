use Test::More tests => 5;
use_ok 'LibreDWG';

# GH #1137: the error API
is( LibreDWG::dwg_errstr(
        $LibreDWG::DWG_ERR_WRONGCRC | $LibreDWG::DWG_ERR_IOERROR
    ),
    'WRONGCRC IOERROR',
    'dwg_errstr'
);
my @got;
LibreDWG::dwg_set_error_handler( sub { push @got, [@_] }, 'mydata' );
my $dwg = LibreDWG::Dwg_Data->new();
my $err = LibreDWG::dwg_read_file( 'nonexistent.dwg', $dwg );
LibreDWG::dwg_set_error_handler(undef);
ok( $err, 'dwg_read_file error' );
is_deeply(
    $got[0],
    [ 0, 'Could not open file: nonexistent.dwg', 'mydata' ],
    'error handler'
);
@got = ();
LibreDWG::dwg_read_file( 'nonexistent.dwg', $dwg );
is( scalar @got, 0, 'error handler reset' );
