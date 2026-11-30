# Database \- Toy project

# Overview

To design a database that supports operations like creating tables, inserting, fetching, deleting rows into tables. 

# Design

Effectively we need to define following classes/structs:

## Database

\`\`\`  
Class Database {  
unordered\_map\<String, Table\> tables  // keyed by table name  
};  
\`\`\`

Tables are stored in an unordered\_map rather than a vector, because a vector moves its elements when it grows, which would invalidate any Table\& handed out earlier. Map nodes never move, so a Table\& stays valid until that table is removed. Table names can be listed (sorted) with tableNames().

## Table

\`\`\`  
Class Table {  
String name;  
Schema schema;  
vector\<Row\> rows;  
};  
\`\`\`

## Column

\`\`\`  
Struct Column{  
String name;  
DataType type;  
}  
\`\`\`  
Where, DataType is:   
\`\`\`  
Enum DataType {  
INT,   
STRING  
}  
\`\`\`

## Schema

\`\`\`  
Class Schema{  
vector\<Column\> columns;  
};  
\`\`\`

## Row

\`\`\`  
Class Row{  
vector\<Value\> values;  
};  
\`\`\`  
Where, Value \= std::variant\<int, string\>

