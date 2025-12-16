#include <SFML/Graphics.hpp>
#include <vector>
#include <queue>
#include <stack>
#include <utility>
#include <algorithm>
#include <chrono>
#include <thread>

struct Cell
{
    int x, y;
};

struct SearchResult
{
    std::vector<Cell> order;
    std::vector<Cell> path;
    bool found = false;
};

SearchResult bfs(const std::vector<std::vector<int>> &maze, Cell start, Cell goal)
{
    const int n = static_cast<int>(maze.size());
    const int m = static_cast<int>(maze[0].size());
    const int dx[4] = {1, -1, 0, 0}; // right, left, down, up
    const int dy[4] = {0, 0, 1, -1}; // right, left, down, up

    std::vector<std::vector<bool>> visited(n, std::vector<bool>(m, false));
    std::vector<std::vector<Cell>> parent(n, std::vector<Cell>(m, {-1, -1}));

    std::queue<Cell> q;
    q.push(start);
    visited[start.x][start.y] = true;

    SearchResult result;

    while (!q.empty())
    {
        Cell c = q.front();
        q.pop();
        result.order.push_back(c);

        if (c.x == goal.x && c.y == goal.y)
        {
            result.found = true;
            break;
        }

        for (int i = 0; i < 4; i++)
        {
            int nx = c.x + dx[i];
            int ny = c.y + dy[i];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m &&
                maze[nx][ny] == 0 && !visited[nx][ny])
            {
                visited[nx][ny] = true;
                parent[nx][ny] = c;
                q.push({nx, ny});
            }
        }
    }

    if (result.found)
    {
        Cell c = goal;
        while (!(c.x == start.x && c.y == start.y))
        {
            result.path.push_back(c);
            c = parent[c.x][c.y];
        }
        result.path.push_back(start);
        std::reverse(result.path.begin(), result.path.end());
    }

    return result;
}

SearchResult dfs(const std::vector<std::vector<int>> &maze, Cell start, Cell goal)
{
    const int n = static_cast<int>(maze.size());
    const int m = static_cast<int>(maze[0].size());
    const int dx[4] = {1, -1, 0, 0}; // right, left, down, up
    const int dy[4] = {0, 0, 1, -1}; // right, left, down, up

    std::vector<std::vector<bool>> visited(n, std::vector<bool>(m, false));
    std::vector<std::vector<Cell>> parent(n, std::vector<Cell>(m, {-1, -1}));

    std::stack<Cell> st;
    st.push(start);
    visited[start.x][start.y] = true;

    SearchResult result;

    while (!st.empty())
    {
        Cell c = st.top();
        st.pop();
        result.order.push_back(c);

        if (c.x == goal.x && c.y == goal.y)
        {
            result.found = true;
            break;
        }

        for (int i = 0; i < 4; i++)
        {
            int nx = c.x + dx[i];
            int ny = c.y + dy[i];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m &&
                maze[nx][ny] == 0 && !visited[nx][ny])
            {
                visited[nx][ny] = true;
                parent[nx][ny] = c;
                st.push({nx, ny});
            }
        }
    }

    if (result.found)
    {
        Cell c = goal;
        while (!(c.x == start.x && c.y == start.y))
        {
            result.path.push_back(c);
            c = parent[c.x][c.y];
        }
        result.path.push_back(start);
        std::reverse(result.path.begin(), result.path.end());
    }

    return result;
}

int main()
{
    const int n = 10, m = 10;
    std::vector<std::vector<int>> maze = {
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1, 0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {1, 1, 0, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0}
    };

    Cell start{0, 0};
    Cell goal{9, 9};

    const int CELL_SIZE = 60;
    const int W = m * CELL_SIZE;
    const int H = n * CELL_SIZE;

    // SFML 3.0 -- VideoMode expects a Vector2u
    sf::RenderWindow window(
        sf::VideoMode(sf::Vector2u(W, H)),
        "Select Algorithm: Click BFS or DFS");

    window.setFramerateLimit(30);

    // Precompute both searches; we will show only the one the user picks.
    SearchResult bfsResult = bfs(maze, start, goal);
    SearchResult dfsResult = dfs(maze, start, goal);

    enum class Mode
    {
        BFS,
        DFS
    };
    Mode mode = Mode::BFS;
    SearchResult *current = nullptr;
    bool modeSelected = false;

    // Simple button hitboxes for menu selection.
    sf::FloatRect bfsButton(
        sf::Vector2f(40.f, static_cast<float>(H) / 2.f - 50.f),
        sf::Vector2f(static_cast<float>(W) / 2.f - 60.f, 100.f));
    sf::FloatRect dfsButton(
        sf::Vector2f(static_cast<float>(W) / 2.f + 20.f, static_cast<float>(H) / 2.f - 50.f),
        sf::Vector2f(static_cast<float>(W) / 2.f - 60.f, 100.f));

    size_t step = 0;
    size_t max_step = 0;

    while (window.isOpen())
    {

        // SFML 3 event system (optional<Event>)
        while (true)
        {
            auto ev = window.pollEvent();
            if (!ev.has_value())
                break;

            if (ev->is<sf::Event::Closed>())
                window.close();

            // Menu selection: click a button to choose BFS or DFS.
            if (!modeSelected && ev->is<sf::Event::MouseButtonPressed>())
            {
                if (auto mouse = ev->getIf<sf::Event::MouseButtonPressed>())
                {
                    sf::Vector2f pos(static_cast<float>(mouse->position.x), static_cast<float>(mouse->position.y));
                    if (bfsButton.contains(pos))
                    {
                        modeSelected = true;
                        mode = Mode::BFS;
                        current = &bfsResult;
                        step = 0;
                        max_step = current->order.size();
                        window.setTitle("Maze Solver - BFS");
                    }
                    else if (dfsButton.contains(pos))
                    {
                        modeSelected = true;
                        mode = Mode::DFS;
                        current = &dfsResult;
                        step = 0;
                        max_step = current->order.size();
                        window.setTitle("Maze Solver - DFS");
                    }
                }
            }
        }

        window.clear(sf::Color::White);

        // draw maze
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
                cell.setPosition(sf::Vector2f(j * CELL_SIZE + 1, i * CELL_SIZE + 1));

                if (maze[i][j] == 1)
                    cell.setFillColor(sf::Color::Black);
                else
                    cell.setFillColor(sf::Color(230, 230, 230));

                window.draw(cell);
            }
        }

        if (!modeSelected)
        {
            // Simple menu: two colored buttons to choose algorithm.
            sf::RectangleShape bfsRect(sf::Vector2f(bfsButton.size.x, bfsButton.size.y));
            bfsRect.setPosition(sf::Vector2f(bfsButton.position.x, bfsButton.position.y));
            bfsRect.setFillColor(sf::Color(120, 180, 255));
            window.draw(bfsRect);

            sf::RectangleShape dfsRect(sf::Vector2f(dfsButton.size.x, dfsButton.size.y));
            dfsRect.setPosition(sf::Vector2f(dfsButton.position.x, dfsButton.position.y));
            dfsRect.setFillColor(sf::Color(255, 170, 120));
            window.draw(dfsRect);

            window.display();
            continue; // Wait for user selection before animating.
        }

        // draw visited cells for the chosen algorithm
        for (size_t k = 0; k < step && k < current->order.size(); k++)
        {
            Cell c = current->order[k];
            sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
            cell.setPosition(sf::Vector2f(c.y * CELL_SIZE + 1, c.x * CELL_SIZE + 1));

            if (c.x == start.x && c.y == start.y)
                cell.setFillColor(sf::Color::Green);
            else if (c.x == goal.x && c.y == goal.y)
                cell.setFillColor(sf::Color::Red);
            else
                cell.setFillColor(sf::Color(150, 200, 255));

            window.draw(cell);
        }

        // draw final path once traversal is done
        if (current->found && step >= max_step)
        {
            for (auto &c : current->path)
            {
                sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
                cell.setPosition(sf::Vector2f(c.y * CELL_SIZE + 1, c.x * CELL_SIZE + 1));
                cell.setFillColor(sf::Color(100, 255, 100));
                window.draw(cell);
            }
        }

        window.display();

        if (step < max_step)
        {
            step++;
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }
    }

    return 0;
}

// g++ main.cpp -o my_sfml_app -I C:\SFML-3.0.2\include -L C:\SFML-3.0.2\lib -l sfml-graphics -l sfml-window -l sfml-system
