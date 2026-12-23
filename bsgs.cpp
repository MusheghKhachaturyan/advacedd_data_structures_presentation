// Baby-step giant-step algorithm for the discrete logarithm problem.
//
// Compile:  g++ -O2 -std=c++17 bsgs.cpp -o bsgs
// Run:      ./bsgs              examples and time measurements
//           ./bsgs 5 3 23 22    solve one problem: g h p n
//
// Requires p < 2^31, so that products fit into 'long long'.
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <unordered_map>
using namespace std;

// Calculates g^x mod p in O(log x) multiplications
long long power( long long g, long long x, long long p ) {
    long long result = 1;
    for ( ; x > 0; x /= 2 ) {
        if ( x % 2 == 1 )
            result = result * g % p;
        g = g * g % p;
    }
    return result;
}

// Trivial solution: tries x = 0, 1, 2, ...
long long trivial( long long g, long long h, long long p, long long n ) {
    long long y = 1;
    for ( long long x = 0; x < n; ++x ) {
        if ( y == h )
            return x;
        y = y * g % p;
    }
    return -1;
}

// Finds x in [0, n), for which g^x = h (mod p). 'n' is the order of 'g'.
long long bsgs( long long g, long long h, long long p, long long n ) {
    long long m = ceil( sqrt( n ) );
    unordered_map<long long, long long> table;
    long long y = 1;
    for ( long long j = 0; j < m; ++j ) {  // Baby steps
        table.emplace( y, j );
        y = y * g % p;
    }
    long long c = power( g, n - m, p );    // Equals g^(-m)
    y = h;
    for ( long long i = 0; i < m; ++i ) {  // Giant steps
        auto it = table.find( y );
        if ( it != table.end() )
            return i * m + it->second;
        y = y * c % p;
    }
    return -1;                             // No solution
}

template <class F>
double measure( F f, long long expected ) {
    auto start = chrono::steady_clock::now();
    long long x = f();
    auto finish = chrono::steady_clock::now();
    if ( x != expected ) { printf( "WRONG ANSWER %lld\n", x ); exit( 1 ); }
    return chrono::duration<double, milli>( finish - start ).count();
}

int main( int argc, char** argv ) {
    if ( argc == 5 ) {
        printf( "%lld\n", bsgs( atoll( argv[1] ), atoll( argv[2] ),
                                atoll( argv[3] ), atoll( argv[4] ) ) );
        return 0;
    }
    printf( "bsgs(5, 3, 23, 22)  = %lld\n", bsgs( 5, 3, 23, 22 ) );
    printf( "bsgs(5, 8, 23, 22)  = %lld\n", bsgs( 5, 8, 23, 22 ) );
    printf( "bsgs(3, 12, 17, 16) = %lld\n", bsgs( 3, 12, 17, 16 ) );
    printf( "bsgs(2, 5, 7, 3)    = %lld\n\n", bsgs( 2, 5, 7, 3 ) );

    // The answer is x = p-2, the worst case for the trivial solution
    long long tests[][2] = { { 1000003, 2 }, { 100000007, 5 }, { 1000000007, 5 } };
    printf( "%12s %14s %10s\n", "p", "trivial, ms", "BSGS, ms" );
    for ( auto& t : tests ) {
        long long p = t[0], g = t[1], n = p - 1, h = power( g, p - 2, p );
        double a = measure( [&] { return trivial( g, h, p, n ); }, p - 2 );
        double b = measure( [&] { return bsgs( g, h, p, n ); }, p - 2 );
        printf( "%12lld %14.2f %10.2f\n", p, a, b );
    }
}
