#include "EnemyComponent.h"
#include "GameState.h"
#include "Core/GameObject.h"
#include "Core/Scene.h"
#include <cmath>

namespace TowerDefence {

    Maths::Vector2f EnemyComponent::GridToWorld(const Maths::Vector2i& cell) const
    {
        return Maths::Vector2f(
            cell.x * cellSize + cellSize * 0.5f,
            cell.y * cellSize + cellSize * 0.5f
        );
    }

    void EnemyComponent::SetPath(const std::vector<Maths::Vector2i>& p, float cs)
    {
        path = p; cellSize = cs;
        currentWaypoint = 0; finished = false; dead = false;
        hp = maxHP;
        if (!path.empty())
        {
            worldTarget = GridToWorld(path[0]);
            GetOwner()->SetPosition(worldTarget);
        }
    }

    void EnemyComponent::TakeDamage(float amount)
    {
        if (dead) return;
        hp -= amount;
        if (hp <= 0.f)
        {
            dead = true;
            GameState::Get().money += reward;
        }
    }

    void EnemyComponent::Update(float dt)
    {
        if (finished || dead || path.empty()) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float dx = worldTarget.x - pos.x;
        float dy = worldTarget.y - pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist <= speed * dt)
        {
            GetOwner()->SetPosition(worldTarget);
            currentWaypoint++;
            if (currentWaypoint >= static_cast<int>(path.size()))
            {
                finished = true;
                Scene* scene = GetOwner()->GetScene();
                if (scene)
                {
                    GameObject* baseObj = scene->FindGameObject("BaseTower");
                    if (baseObj)
                    {
                        auto* base = baseObj->GetComponent<BaseTowerComponent>();
                        if (base) base->TakeDamage(damage);
                    }
                    else
                    {
                        GameState::Get().playerHP -= damage;
                        if (GameState::Get().playerHP <= 0)
                            GameState::Get().gameOver = true;
                    }
                }
                return;
            }
            worldTarget = GridToWorld(path[currentWaypoint]);
        }
        else
        {
            float nx = dx / dist, ny = dy / dist;
            GetOwner()->SetPosition(Maths::Vector2f(
                pos.x + nx * speed * dt,
                pos.y + ny * speed * dt));
        }
    }

    void EnemyComponent::Render(sf::RenderWindow* window)
    {
        if (finished || dead) return;
        Maths::Vector2f pos = GetOwner()->GetPosition();
        float           radius = cellSize * 0.35f;

        float ratio = std::max(0.f, hp / maxHP);
        sf::Color col(
            static_cast<uint8_t>((1.f - ratio) * 255),
            static_cast<uint8_t>(ratio * 200),
            0);

        sf::CircleShape circle(radius);
        circle.setFillColor(col);
        circle.setOutlineColor(sf::Color(30, 30, 30));
        circle.setOutlineThickness(1.5f);
        circle.setOrigin(sf::Vector2f(radius, radius));
        circle.setPosition(sf::Vector2f(pos.x, pos.y));
        window->draw(circle);

       
        float barW = cellSize * 0.8f, barH = 5.f;
        float barX = pos.x - barW * 0.5f, barY = pos.y - radius - 8.f;
        sf::RectangleShape bgBar(sf::Vector2f(barW, barH));
        bgBar.setFillColor(sf::Color(80, 80, 80));
        bgBar.setPosition(sf::Vector2f(barX, barY));
        window->draw(bgBar);
        sf::RectangleShape hpBar(sf::Vector2f(barW * ratio, barH));
        hpBar.setFillColor(col);
        hpBar.setPosition(sf::Vector2f(barX, barY));
        window->draw(hpBar);
    }

    void EnemyComponent::Present()
    {
        if (dead || finished) GetOwner()->MarkForDeletion();
    }

    bool EnemyComponent::IsFinished() const { return finished; }
    bool EnemyComponent::IsDead()     const { return dead; }
}