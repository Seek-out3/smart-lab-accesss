using LabAccess.Models;
using MongoDB.Driver;

namespace LabAccess.Services;

// Opens the database and exposes its two collections
public class MongoDbService
{
    // A collection is like a table: a group of documents
    public IMongoCollection<Person> People { get; }
    public IMongoCollection<AccessLog> AccessLogs { get; }

    public MongoDbService(IConfiguration config)
    {
        // read the settings from appsettings.json
        var connectionString = config["MongoDb:ConnectionString"];
        var databaseName = config["MongoDb:DatabaseName"];

        var client = new MongoClient(connectionString);   // connect to MongoDB
        var database = client.GetDatabase(databaseName);  // pick our database

        People = database.GetCollection<Person>("People");
        AccessLogs = database.GetCollection<AccessLog>("AccessLogs");
    }
}