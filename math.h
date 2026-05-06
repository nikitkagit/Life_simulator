#ifndef H_LS_MATH
#define H_LS_MATH

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>



class LSMath
{
public:
    static float linterp(float A, float B, float tA, float norm)
    {
        return tA/norm * A + (1.f - tA/norm) * B;
    };
    static sf::Color linterp(sf::Color A, sf::Color B, float tA, float norm)
    {
        return sf::Color(
                (unsigned char)(LSMath::linterp(A.r, B.r, tA, norm)),
                (unsigned char)(LSMath::linterp(A.g, B.g, tA, norm)),
                (unsigned char)(LSMath::linterp(A.b, B.b, tA, norm)),
                (unsigned char)(LSMath::linterp(A.a, B.a, tA, norm))
        );
    }
    static sf::Vector2i rotate(sf::Vector2i pos)
    {
        sf::Vector2i res = pos;
        const int x = pos.x;
        const int y = pos.y;
        res.x += (x*x - x*y - 2)*y/2;
        res.y += (-y*y -x*y + 2)*x/2;
        return res;
    }
    static sf::Vector2i rotate_ccw(sf::Vector2i pos)
    {
        const int x = (-pos.x);
        const int y = (pos.y);
        const sf::Vector2i v = rotate({x, y});
        return {(-v.x), (-v.y)};
    }
};



#endif // H_LS_MATH