using MongoDB.Bson;
using MongoDB.Bson.Serialization.Attributes;

namespace LabAccess.Models;

// A person allowed to use the lab
public class Person
{
    [BsonId]                                // this field is the MongoDB document ID
    [BsonRepresentation(BsonType.ObjectId)] // stored as ObjectId, used as string in C#
    public string? Id { get; set; }

    public string FullName { get; set; } = "";  // display name
    public string CardUid { get; set; } = "";   // card ID, e.g. "01020304"
    public bool IsActive { get; set; } = true;  // false = access blocked
}