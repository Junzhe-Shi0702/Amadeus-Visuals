#pragma once
#include "geometry.hpp"
// Key light: neutral, camera on +Z. All lengths are in arbitrary studio units.
namespace pigment {
const Paint navy{rgb(0x102444),.265f,.51f,0,Shell}, ink{rgb(0x11162a),.39f,.28f,0,Fabric},
 blue{rgb(0x1851af),.21f,.46f,0,Opal}, iris{rgb(0x4dcae1),.185f,.38f,.11f,Crystal},
 china{rgb(0xf9f2db),.225f,.08f,0,Porcelain}, vermilion{rgb(0xff3825),.235f,.25f,.07f,Shell},
 gilt{rgb(0xffc573),.215f,.91f,0,Alloy}, bronze{rgb(0xb06838),.31f,.79f,0,Alloy},
 alu{rgb(0xb5d5eb),.22f,.84f,0,Alloy}, velvet{rgb(0x151125),.68f,.022f,0,Fabric},
 wood{rgb(0x44242b),.295f,.12f,0,Rock}, paper{rgb(0xe2eadf),.58f,.06f,0,Stone};
}
