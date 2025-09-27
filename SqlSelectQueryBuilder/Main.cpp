#include "SqlSelectQueryBuilder.h"
#include <iostream>
#include <pqxx/pqxx>
#include <windows.h>

static void SetConsoleToUTF8()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::ios_base::sync_with_stdio(false);
    std::wcout.imbue(std::locale(""));
}

int main()
{
    SetConsoleToUTF8();
    try
    {
        pqxx::connection Connection("dbname=testdb user=postgres password=qwerty host=localhost");

        {
            pqxx::work Work(Connection);
            Work.exec("DROP TABLE IF EXISTS students;");
            Work.exec("CREATE TABLE students (id INT, name TEXT, phone TEXT);");
            Work.exec("INSERT INTO students VALUES (1, 'TestName1', '12345'), (2, 'TestName2', '67890');");
            Work.exec("INSERT INTO students VALUES (25, 'TestName3', '11111'), (26, 'TestName4', '22222');");
            Work.commit();
        }
        {
            pqxx::work Work(Connection);
            SqlSelectQueryBuilder Builder;
            Builder.AddColumn("name").AddColumn("phone");
            Builder.AddFrom("students");
            Builder.AddWhere("id", "1").AddWhere("name", "TestName1");
            pqxx::result Result = Work.exec(Builder.BuildQuery());
            std::cout << "Query 1 result:" << std::endl;
            for (const auto& Row : Result)
                std::cout << Row["name"].c_str() << " - " << Row["phone"].c_str() << std::endl;
        }
        {
            pqxx::work Work(Connection);
            SqlSelectQueryBuilder Builder;
            Builder.AddColumns({"name", "phone"});
            Builder.AddFrom("students");
            Builder.AddWhere({{"id", "2"}, {"name", "TestName2"}});
            pqxx::result Result = Work.exec(Builder.BuildQuery());
            std::cout << "Query 2 result:" << std::endl;
            for (const auto& Row : Result)
                std::cout << Row["name"].c_str() << " - " << Row["phone"].c_str() << std::endl;
        }
        {
            pqxx::work Work(Connection);
            AdvancedSqlSelectQueryBuilder Builder;
            Builder.AddColumns({"id", "name", "phone"});
            Builder.AddFrom("students");
            Builder.AddWhereGreater("id", "2");
            pqxx::result Result = Work.exec(Builder.BuildQuery());
            std::cout << "Query 3 result:" << std::endl;
            for (const auto& Row : Result)
                std::cout << Row["id"].c_str() << " - " << Row["name"].c_str() << " - " << Row["phone"].c_str()
                          << std::endl;
        }
    }
    catch (const std::exception& Exception)
    {
        std::cerr << "DB error: " << Exception.what() << std::endl;
        return 1;
    }

    return 0;
}
