#ifndef ENTITY_H
#define ENTITY_H

#include <map>
#include <vector>
#include "cs3113.h"

enum Direction { LEFT, UP, RIGHT, DOWN, ATTACK_LEFT, ATTACK_RIGHT, ATTACK_FACE_RIGHT, ATTACK_FACE_LEFT };
enum EntityStatus {ACTIVE, INACTIVE};
enum TextureType {SINGLE, ATLAS};
enum EntityType {PLAYER, NPC, PROJECTILE, TILE, NONE};
enum MovementType {INSTANT, ACCELERATION};

class Entity {
private:
    Vector2 mPosition;
    Vector2 mMovement;

    Vector2 mVelocity;
    Vector2 mAcceleration;

    Vector2 mScale;
    Vector2 mColliderDimensions;
    
    Texture2D mTexture;
    TextureType mTextureType;
    Vector2 mSpriteSheetDimensions;

    MovementType mMovementType;

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;
    
    std::map<Direction, std::vector<int>> mAnimationAtlas;
    std::vector<int> mAnimationIndices;
    Direction mDirection;
    EntityStatus mStatus = ACTIVE;
    int mFrameSpeed;
    int mCurrentFrameIndex = 0;

    float mAnimationTime = 0.0f;

    bool mAlwaysAnimate = false;

    int mSpeed;
    float mAngle;

    void resetColliderFlags() 
    {
        mIsCollidingTop    = false;
        mIsCollidingBottom = false;
        mIsCollidingRight  = false;
        mIsCollidingLeft   = false;
    }

public:
    static const int DEFAULT_SIZE        = 250;
    static const int DEFAULT_SPEED       = 200;
    static const int DEFAULT_FRAME_SPEED = 14;
    static constexpr float Y_COLLISION_THRESHOLD = 0.5f;

    Entity();
    Entity(Vector2 position, Vector2 scale, const char *textureFilepath);

    Entity(Vector2 position, Vector2 scale, const char *textureFilepath, 
        TextureType textureType, Vector2 spriteSheetDimensions, 
        std::map<Direction, std::vector<int>> animationAtlas);
    Entity(Vector2 position, Vector2 scale, Texture2D texture);
    Entity(Vector2 position, Vector2 scale, Texture2D texture, 
           TextureType textureType, Vector2 spriteSheetDimensions, 
           std::map<Direction, std::vector<int>> animationAtlas);
    ~Entity();

    void update(float deltaTime);
    void render();
    void normaliseMovement() { Normalise(&mMovement); };

    void setMovementType(MovementType newMovementType) { mMovementType = newMovementType; }

    void setTexture(Texture2D newTexture, TextureType textureType=SINGLE);
    void setDirection(Direction newDirection) { mDirection = newDirection; }
    
    void displayCollider();
    bool isColliding(Entity *other) const;
    void animate(float deltaTime);
    void checkCollisionY(Entity *other, int num_of_collidable_entities);
    void checkCollisionX(Entity *other, int num_of_collidable_entities);

    void moveUp()    { mMovement.y = -1; mDirection = UP;    }
    void moveDown()  { mMovement.y =  1; mDirection = DOWN;  }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; }

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getAcceleration()          const { return mAcceleration;          }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mScale;                 }
    Vector2     getSpriteSheetDimensions() const { return mSpriteSheetDimensions; }
    Texture2D   getTexture()               const { return mTexture;               }
    TextureType getTextureType()           const { return mTextureType;           }
    Direction   getDirection()             const { return mDirection;             }
    int         getFrameSpeed()            const { return mFrameSpeed;            }
    int         getSpeed()                 const { return mSpeed;                 }
    float       getAngle()                 const { return mAngle;                 }
    bool        isActive()                 const { return mStatus == ACTIVE ? true : false; }


    std::map<Direction, std::vector<int>> getAnimationAtlas() const { return mAnimationAtlas; }

    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                }
    void setMovement(Vector2 newMovement)
        { mMovement = newMovement;                }
    void setVelocity(Vector2 newVelocity)
        { mVelocity = newVelocity;                }
    void setAcceleration(Vector2 newAcceleration)
        { mAcceleration = newAcceleration;        }
    void setScale(Vector2 newScale)
        { mScale = newScale;                      }
    void setColliderDimensions(Vector2 newDimensions) 
        { mColliderDimensions = newDimensions;    }
    void setSpriteSheetDimensions(Vector2 newDimensions) 
        { mSpriteSheetDimensions = newDimensions; }
    void setSpeed(int newSpeed)
        { mSpeed  = newSpeed;                     }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                 }
    void setAngle(float newAngle) 
        { mAngle = newAngle;                      }
    void setAlwaysAnimate(bool alwaysAnimate) 
        { mAlwaysAnimate = alwaysAnimate;         }
};

#endif