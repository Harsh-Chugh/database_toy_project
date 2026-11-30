#include "../database.h"

#include <iostream>
#include <string>

namespace
{
    int failures = 0;

#define CHECK(condition)                                                   \
    do                                                                     \
    {                                                                      \
        if (!(condition))                                                  \
        {                                                                  \
            std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK failed: " \
                      << #condition << "\n";                               \
            ++failures;                                                    \
        }                                                                  \
    } while (false)

    // Returns true if fn() throws an exception of type E.
    template <typename E, typename Fn>
    bool throws(Fn fn)
    {
        try
        {
            fn();
        }
        catch (const E &)
        {
            return true;
        }
        catch (...)
        {
            return false;
        }
        return false;
    }

    Schema userSchema()
    {
        return Schema({{"id", DataType::INT}, {"name", DataType::STRING}});
    }

    void referenceSurvivesCreatingManyTables()
    {
        Database db;
        Table &users = db.createTable("users", userSchema());

        // Enough inserts to force the old vector-based storage to reallocate
        // several times, and the unordered_map to rehash.
        for (int i = 0; i < 200; ++i)
        {
            db.createTable("table_" + std::to_string(i), userSchema());
        }

        users.insertRow({1, std::string("alice")});

        CHECK(&users == &db.getTable("users"));
        CHECK(users.name() == "users");
        CHECK(db.getTable("users").readAll().size() == 1);
    }

    void duplicateNameThrows()
    {
        Database db;
        db.createTable("users", userSchema()).insertRow({1, std::string("alice")});

        CHECK(throws<std::invalid_argument>([&]
                                            { db.createTable("users", userSchema()); }));

        // The existing table is untouched.
        CHECK(db.tableNames().size() == 1);
        CHECK(db.getTable("users").readAll().size() == 1);
    }

    void missingTableThrows()
    {
        Database db;
        db.createTable("users", userSchema());
        const Database &constDb = db;

        CHECK(throws<std::out_of_range>([&]
                                        { db.getTable("usres"); }));
        CHECK(throws<std::out_of_range>([&]
                                        { constDb.getTable("usres"); }));

        try
        {
            db.getTable("usres");
        }
        catch (const std::out_of_range &error)
        {
            CHECK(std::string(error.what()) == "Table not found: usres");
        }
    }

    void emptyNameThrowsAndLeavesNoEntry()
    {
        Database db;

        CHECK(throws<std::invalid_argument>([&]
                                            { db.createTable("", userSchema()); }));
        CHECK(db.tableNames().empty());
        CHECK(throws<std::out_of_range>([&]
                                        { db.getTable(""); }));
    }

    void tableNamesAreSorted()
    {
        Database db;
        CHECK(db.tableNames().empty());

        db.createTable("orders", userSchema());
        db.createTable("accounts", userSchema());
        db.createTable("users", userSchema());

        const std::vector<std::string> expected{"accounts", "orders", "users"};
        CHECK(db.tableNames() == expected);
    }
} // namespace

int main()
{
    referenceSurvivesCreatingManyTables();
    duplicateNameThrows();
    missingTableThrows();
    emptyNameThrowsAndLeavesNoEntry();
    tableNamesAreSorted();

    if (failures == 0)
    {
        std::cout << "All tests passed\n";
        return 0;
    }
    std::cerr << failures << " check(s) failed\n";
    return 1;
}
