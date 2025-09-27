#pragma once
#include <algorithm>
#include <map>
#include <sstream>
#include <string>
#include <vector>

class SqlSelectQueryBuilder
{
protected:
    std::vector<std::string> Columns;
    std::string Table;
    std::vector<std::string> Where;

public:
    SqlSelectQueryBuilder& AddColumn(const std::string& Column) noexcept
    {
        Columns.push_back(Column);
        return *this;
    }

    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& AddColumns) noexcept
    {
        Columns.insert(Columns.end(), AddColumns.begin(), AddColumns.end());
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(const std::string& SetTable) noexcept
    {
        Table = SetTable;
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::string& Key, const std::string& Value) noexcept
    {
        if (std::all_of(Value.begin(), Value.end(), ::isdigit))
            Where.emplace_back(Key + "=" + Value);
        else
            Where.emplace_back(Key + "=" + Wrap(Value));
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& Map) noexcept
    {
        for (const auto& Elem : Map)
        {
            if (std::all_of(Elem.second.begin(), Elem.second.end(), ::isdigit))
                Where.emplace_back(Elem.first + "=" + Elem.second);
            else
                Where.emplace_back(Elem.first + "=" + Wrap(Elem.second));
        }
        return *this;
    }

    std::string BuildQuery() const noexcept
    {
        std::ostringstream Query;
        Query << "SELECT ";
        if (Columns.empty())
            Query << "*";
        else
        {
            for (size_t Index = 0; Index < Columns.size(); ++Index)
            {
                if (Index > 0)
                    Query << ", ";
                Query << Columns[Index];
            }
        }
        Query << " FROM " << Table;
        if (!Where.empty())
        {
            Query << " WHERE ";
            for (size_t Index = 0; Index < Where.size(); ++Index)
            {
                if (Index > 0)
                    Query << " AND ";
                Query << Where[Index];
            }
        }
        Query << ";";
        return Query.str();
    }

private:
    std::string Wrap(const std::string& Target) noexcept { return "'" + Target + "'"; }
};

class AdvancedSqlSelectQueryBuilder : public SqlSelectQueryBuilder
{
public:
    AdvancedSqlSelectQueryBuilder& AddWhereGreater(const std::string& Key, const std::string& Value) noexcept
    {
        Where.emplace_back(Key + ">" + Value);
        return *this;
    }

    AdvancedSqlSelectQueryBuilder& AddWhereLess(const std::string& Key, const std::string& Value) noexcept
    {
        Where.emplace_back(Key + "<" + Value);
        return *this;
    }
};
