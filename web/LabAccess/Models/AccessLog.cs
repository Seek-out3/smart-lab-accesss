using MongoDB.Bson;
using MongoDB.Bson.Serialization.Attributes;

namespace LabAccess.Models;

// One line per access attempt
public class AccessLog
{
    [BsonId]
    [BsonRepresentation(BsonType.ObjectId)]
    public string? Id { get; set; }

    public string CardUid { get; set; } = "";     // card that was scanned
    public string PersonName { get; set; } = "";  // name, or "Unknown"
    public bool Granted { get; set; }             // true = door opened
    public string Reason { get; set; } = "";      // why granted or denied
    public DateTime Timestamp { get; set; } = DateTime.Now; // when it happened
}