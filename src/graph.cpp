#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept
{
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept
{
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept
{
    std::size_t count = 0;
    for (const auto &entry : adjacency_)
    {
        count += entry.second.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex &vertex)
{
    return adjacency_.insert({vertex, {}}).second;
}

bool Graph::addEdge(const Vertex &from, const Vertex &to, int weight)
{
    auto fromIt = adjacency_.find(from);
    if (fromIt == adjacency_.end())
    {
        return false;
    }
    if (containsEdge(from, to))
    {
        return false;
    }
    fromIt->second.push_back(to);
    weights_[{from, to}] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex &vertex)
{
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end())
    {
        return false;
    }
    for (const auto &to : it->second)
    {
        weights_.erase({vertex, to});
    }
    adjacency_.erase(it);
    for (auto &entry : adjacency_)
    {
        auto &list = entry.second;
        auto newEnd = std::remove(list.begin(), list.end(), vertex);
        if (newEnd != list.end())
        {
            list.erase(newEnd, list.end());
            weights_.erase({entry.first, vertex});
        }
    }
    return true;
}

bool Graph::removeEdge(const Vertex &from, const Vertex &to)
{
    auto fromIt = adjacency_.find(from);
    if (fromIt == adjacency_.end())
    {
        return false;
    }
    auto &list = fromIt->second;
    auto newEnd = std::remove(list.begin(), list.end(), to);
    if (newEnd == list.end())
    {
        return false;
    }
    list.erase(newEnd, list.end());
    weights_.erase({from, to});
    return true;
}

bool Graph::containsVertex(const Vertex &vertex) const
{
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex &from, const Vertex &to) const
{
    auto fromIt = adjacency_.find(from);
    if (fromIt == adjacency_.end())
    {
        return false;
    }
    const auto &list = fromIt->second;
    return std::find(list.begin(), list.end(),
                     to) != list.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex &vertex) const
{
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end())
    {
        return {};
    }
    std::vector<Vertex> result = it->second;
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex &from, const Vertex &to) const
{
    auto it = weights_.find({from, to});
    if (it == weights_.end())
    {
        return -1;
    }
    return it->second;
}

std::vector<Graph::Vertex> Graph::vertices() const
{
    std::vector<Vertex> result;
    for (const auto &entry : adjacency_)
    {
        result.push_back(entry.first);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const
{
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto &entry : adjacency_)
    {
        for (const auto &to : entry.second)
        {
            result.emplace_back(entry.first, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex &start) const
{
    std::vector<Vertex> result;

    if (!containsVertex(start))
    {
        return result;
    }

    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty())
    {
        Vertex current = q.front();
        q.pop();
        result.push_back(current);

        for (const auto &next : neighbors(current))
        {
            if (visited.insert(next).second)
            {
                q.push(next);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex &start) const
{
    std::vector<Vertex> result;
    std::stack<Vertex> s;
    std::unordered_set<Vertex> visited;

    if (!containsVertex(start))
    {
        return result;
    }

    s.push(start);

    while (!s.empty())
    {
        Vertex current = s.top();
        s.pop();
        if (!visited.insert(current).second)
        {
            continue;
        }
        result.push_back(current);

        auto next = neighbors(current);
        for (auto it = next.rbegin(); it != next.rend(); ++it)
        {
            if (visited.find(*it) == visited.end())
            {
                s.push(*it);
            }
        }
    }

    return result;
}

bool Graph::hasPath(const Vertex &from, const Vertex &to) const
{
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    if (!containsVertex(from) || !containsVertex(to))
    {
        return false;
    }
    if (from == to)
    {
        return true;
    }

    q.push(from);
    visited.insert(from);

    while (!q.empty())
    {
        Vertex current = q.front();
        q.pop();

        for (const auto &next : neighbors(current))
        {
            if (next == to)
            {
                return true;
            }
            if (visited.insert(next).second)
            {
                q.push(next);
            }
        }
    }

    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex &from, const Vertex &to) const
{
    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;
    std::unordered_map<Vertex, Vertex> parent;

    if (!containsVertex(from) || !containsVertex(to))
    {
        return {};
    }

    if (from == to)
    {
        return {from};
    }

    q.push(from);
    visited.insert(from);

    bool found = false;
    while (!q.empty() && !found)
    {
        Vertex current = q.front();
        q.pop();

        for (const auto &next : neighbors(current))
        {
            if (visited.insert(next).second)
            {
                parent[next] = current;
                if (next == to)
                {
                    found = true;
                    break;
                }
                q.push(next);
            }
        }
    }
    if (!found)
    {
        return {};
    }
    std::vector<Vertex> result;
    Vertex current = to;
    while (current != from)
    {
        result.push_back(current);
        current = parent[current];
    }
    result.push_back(from);
    std::reverse(result.begin(), result.end());
    return result;
}
