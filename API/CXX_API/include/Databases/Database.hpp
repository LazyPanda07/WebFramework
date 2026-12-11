#pragma once

#include "DatabaseInterfaces/IDatabase.hpp"

#include "Table.hpp"

namespace framework::utility
{
	class ExecutorSettings;
}

namespace framework
{
	template<typename T>
	concept DatabaseImplementation = requires
	{
		{ std::string(T::databaseImplementationName) } -> std::same_as<std::string>;
	};

	class Database
	{
	public:
		static Database __createDatabase(interfaces::IDatabase* implementation);

	private:
		interfaces::IDatabase* implementation;

	private:
		Database(interfaces::IDatabase* implementation);

	public:
		/**
		 * @brief Check if table exists in database
		 * @param tableName Name of table
		 * @param outTable Optional parameter. Also receive Table instance
		 * @return 
		 */
		bool contains(std::string_view tableName, Table* outTable = nullptr) const;

		/**
		 * @brief Returns the table with the specified name.
		 * @param tableName The name of the table to retrieve.
		 * @return A Table object corresponding to the specified table name.
		 */
		Table getTable(std::string_view tableName) const;

		/**
		 * @brief Tries to get table from database or create if can't get
		 * @param tableName Name of table
		 * @param createTableQuery Create table query if can't get table. Can be empty for getting existing table
		 * @return 
		 */
		Table getOrCreateTable(std::string_view tableName, std::string_view createTableQuery);

		/**
		 * @brief Returns a view of the database name for this object. This const method does not modify the object.
		 * @return A std::string_view referencing the database name. The view does not own the underlying characters; its validity is tied to the lifetime and state of the object.
		 */
		std::string_view getDatabaseName() const;

		/**
		 * @brief Returns the database file name.
		 * @return The database file name as a std::string.
		 */
		std::string getDatabaseFileName() const;

		~Database() = default;

		friend class HttpRequest;
		friend class utility::ExecutorSettings;
	};
}

namespace framework
{
	inline Database Database::__createDatabase(interfaces::IDatabase* implementation)
	{
		return Database(implementation);
	}

	inline Database::Database(interfaces::IDatabase* implementation) :
		implementation(implementation)
	{

	}

	inline bool Database::contains(std::string_view tableName, Table* outTable) const
	{
		interfaces::ITable* table = nullptr;
		bool result = implementation->contains(tableName.data(), &table);

		if (result && outTable)
		{
			*outTable = Table(table);
		}

		return result;
	}

	inline Table Database::getTable(std::string_view tableName) const
	{
		return Table(implementation->get(tableName.data()));
	}

	inline Table Database::getOrCreateTable(std::string_view tableName, std::string_view createTableQuery)
	{
		return Table(implementation->getOrCreateTable(tableName.data(), createTableQuery.data()));
	}

	inline std::string_view Database::getDatabaseName() const
	{
		return implementation->getDatabaseName();
	}

	inline std::string Database::getDatabaseFileName() const
	{
		return implementation->getDatabaseFileName();
	}
}
