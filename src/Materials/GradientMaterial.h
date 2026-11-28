#pragma once

#include "Material.h"
#include "../Math/Mathematics.h"
#include "../Math/Vector2D.h"
#include "PreparedMaterialRotation.h"

template<size_t colorCount>
class GradientMaterial : public Material {
private:
    ProtoRGBColor rgbColors[colorCount];
    ProtoRGBColor* baseRGBColors;
    ProtoRGBColor ownedBaseRGBColors[colorCount];
    bool ownsBaseRGBColors = false;
    Vector2D positionOffset;
    Vector2D rotationOffset;//point to rotate about
    float gradientPeriod = 1.0f;
    float rotationAngle = 0.0f;//rotate input xyPosition
    bool isRadial = false;
    bool isStepped = false;
    PreparedMaterialRotation rotation;
  
public:
    GradientMaterial(ProtoRGBColor* rgbColors, float gradientPeriod, bool isRadial,
                     bool isStepped = false, bool copyBaseColors = false){
        this->gradientPeriod = gradientPeriod;
        this->isRadial = isRadial;
        this->isStepped = isStepped;
        this->baseRGBColors = rgbColors;
        this->ownsBaseRGBColors = copyBaseColors;

        for(uint8_t i = 0; i < colorCount; i++){
            this->rgbColors[i] = rgbColors[i];
            if (copyBaseColors) ownedBaseRGBColors[i] = rgbColors[i];
        }
    }


    //x 0->1 mapping all counts of colors, linearly interpolating

    //xy offset
    //rotation offset
    //gradient period

    void SetPositionOffset(Vector2D positionOffset){
        this->positionOffset = positionOffset;
    }
    
    void SetRotationOffset(Vector2D rotationOffset){
        this->rotationOffset = rotationOffset;
    }

    void SetRotationAngle(float rotationAngle){
        if (this->rotationAngle == rotationAngle) return;
        this->rotationAngle = rotationAngle;
        rotation.SetAngle(rotationAngle);
    }

    void SetGradientPeriod(float gradientPeriod){
        this->gradientPeriod = gradientPeriod;  
    }

    void HueShift(float hueDeg){
        for(uint8_t i = 0; i < colorCount; i++){
            rgbColors[i] = (ownsBaseRGBColors ? ownedBaseRGBColors[i] : baseRGBColors[i]).HueShift(hueDeg);
        }
    }

    // [CUSTOM - Firaskh123 fork] Pure (full saturation, full value) colour of a hue in degrees.
    static ProtoRGBColor PureHueColor(float hueDeg){
        float h = fmodf(hueDeg, 360.0f);
        if (h < 0.0f) h += 360.0f;
        const float hp = h / 60.0f;
        const int sector = static_cast<int>(hp);
        const float f = hp - static_cast<float>(sector);
        const uint8_t rise = static_cast<uint8_t>(255.0f * f + 0.5f);
        const uint8_t fall = static_cast<uint8_t>(255.0f * (1.0f - f) + 0.5f);
        switch (sector % 6) {
            case 0: return ProtoRGBColor(255, rise, 0);
            case 1: return ProtoRGBColor(fall, 255, 0);
            case 2: return ProtoRGBColor(0, 255, rise);
            case 3: return ProtoRGBColor(0, fall, 255);
            case 4: return ProtoRGBColor(rise, 0, 255);
            default: return ProtoRGBColor(255, 0, fall);
        }
    }

    // Every colour slot gets the same pure hue (flat colour): 0 = (255,0,0), 120 = (0,255,0), 240 = (0,0,255).
    void SetUniformHue(float hueDeg){
        const ProtoRGBColor c = PureHueColor(hueDeg);
        for(uint8_t i = 0; i < colorCount; i++){
            rgbColors[i] = c;
        }
    }

    // One colour slot gets its own pure hue (used by the gradient mix).
    void SetSlotHue(uint8_t slot, float hueDeg){
        if (slot < colorCount) rgbColors[slot] = PureHueColor(hueDeg);
    }

    void UpdateRGB(){
        for(uint8_t i = 0; i < colorCount; i++){
            rgbColors[i] = ownsBaseRGBColors ? ownedBaseRGBColors[i] : baseRGBColors[i];
        }
    }
    
    ProtoRGBColor GetRGB(Vector3D position, Vector3D normal, Vector3D uvw) override {
        if(rotationAngle != 0){
            position = rotation.Apply(position);
        }

        float pos = 0;
        position = position - Vector3D(positionOffset.X, positionOffset.Y, 0);
        
        if (isRadial){
            pos = sqrtf(position.X * position.X + position.Y * position.Y);
            pos = fabs(fmodf(pos, gradientPeriod));
        }
        else{
            //from x position, fit into bucket ratio
            //modulo x value into x range from start position to end position
            pos = fabs(fmodf(position.X, gradientPeriod));
        }
        
        //map from modulo'd x value to color count minimum
        float ratio = Mathematics::Map(pos, 0.0f, gradientPeriod, 0.0f, float(colorCount));
        uint8_t startBox = floor(ratio);
        uint8_t endBox = startBox + 1 >= (uint8_t)colorCount ? 0 : startBox + 1;
        
        ProtoRGBColor rgb;

        if(isStepped){
            rgb = rgbColors[startBox];
        }
        else{
            float mu = Mathematics::Map(ratio, float(startBox), float(startBox + 1), 0.0f, 1.0f);//calculate mu between boxes

            rgb = ProtoRGBColor::InterpolateColors(rgbColors[startBox], rgbColors[endBox], mu);
        }

        return rgb;
    }
};
