#include <gtest/gtest.h>
#include <list>

using DigitList = std::list<int> ;

DigitList	add( DigitList const & lh, DigitList const & rh)
{
    DigitList result ;

    auto lstart= lh.begin() ;
    auto lcur= lh.end() ;
    auto rstart= rh.begin() ;
    auto rcur= rh.end() ;

    int ldigit, rdigit, carry = 0 ;

    while ( (lcur != lstart ) || (rcur != rstart ) || carry ) {
      ldigit= ( lcur != lstart ) ? *( -- lcur ) : 0 ;
      rdigit= ( rcur != rstart ) ? *( -- rcur ) : 0 ;

      int sum= ldigit + rdigit + carry ;
      if ( sum > 9 ) {
        carry= 1 ;
        sum -= 10 ;
      }
        else { carry= 0 ; }

      result.push_front( sum ) ;
    }

    return result ;
}

TEST( AddList, Regular )
{
    ASSERT_EQ( ( DigitList{4,6,8} ), add( DigitList{ 1,2,3 }, DigitList{ 3,4,5 } ) ) ;
    ASSERT_EQ( ( DigitList{5,5} ), add( DigitList{ 5,0 }, DigitList{ 5 } ) ) ;
    ASSERT_EQ( ( DigitList{5,5} ), add( DigitList{ 5 }, DigitList{ 5,0 } ) ) ;
}

TEST( AddList, Empties )
{
    ASSERT_EQ( DigitList{}, add( DigitList{}, DigitList{} ) ) ;
    ASSERT_EQ( ( DigitList{2,2,3} ), add( DigitList{2,2,3}, DigitList{} ) ) ;
    ASSERT_EQ( ( DigitList{2,2,3} ), add( DigitList{}, DigitList{2,2,3} ) ) ;
}

TEST( AddList, Carry )
{
    ASSERT_EQ( ( DigitList{ 3,2,2 } ), add( DigitList{ 2,0,8 }, DigitList{ 1,1,4 } ) ) ;
    ASSERT_EQ( ( DigitList{ 2,1,2 } ), add( DigitList{ 2,0,8 }, DigitList{ 4 } ) ) ;
    ASSERT_EQ( ( DigitList{ 2,1,2 } ), add( DigitList{ 4 }, DigitList{ 2,0,8 } ) ) ;
}

TEST( AddList, CarryDigit )
{
    ASSERT_EQ( ( DigitList{ 1,3,1,2 } ), add( DigitList{ 7,8,3 }, DigitList{ 5,2,9 } ) ) ;
    ASSERT_EQ( ( DigitList{ 1,0,1,2 } ), add( DigitList{ 9,8,3 }, DigitList{ 2,9 } ) ) ;
}

