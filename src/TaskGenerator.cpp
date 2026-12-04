#include "TaskGenerator.hpp"
#include <fstream>
#include <random>
#include <algorithm>

bool TaskGenerator::loadTasksFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    
    if (!file.is_open())
    {
        return false;
    }

    tasks.clear();
    taskUsage.clear();

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            tasks.push_back(line);
            taskUsage.push_back(0);
        }
    }

    return true;
}

std::size_t TaskGenerator::getTaskCount() const
{
    return tasks.size();
}

bool TaskGenerator::hasTasks() const
{
    return !tasks.empty();
}

bool TaskGenerator::validateParameters(int variantCount, int tasksPerVariant) const
{
    if (variantCount <= 0 || tasksPerVariant <= 0)
    {
        return false;
    }

    if (static_cast<std::size_t>(tasksPerVariant) > tasks.size())
    {
        return false;
    }

    return true;
}

std::vector<std::string> TaskGenerator::generateVariant(int count)
{
    if (count <= 0 || static_cast<std::size_t>(count) > tasks.size())
    {
        return {};
    }

    std::vector<int> indexes;

    for (int i = 0; i < tasks.size(); ++i)
    {
        indexes.push_back(i);
    }

    std::random_device rd;
    std::mt19937 generator(rd());
    
    std::shuffle(indexes.begin(), indexes.end(), generator);

    std::stable_sort(indexes.begin(), indexes.end(), [this](int a, int b) { return taskUsage[a] < taskUsage[b]; });

    std::vector<std::string> result;

    for (int i = 0; i < count; ++i)
    {
        result.push_back(tasks[indexes[i]]);
        taskUsage[indexes[i]]++;
    }

    return result;
}