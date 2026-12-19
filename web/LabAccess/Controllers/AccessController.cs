using LabAccess.Models;
using LabAccess.Services;
using Microsoft.AspNetCore.Mvc;
using MongoDB.Driver;

namespace LabAccess.Controllers;

public class AccessController : Controller
{
    private readonly MongoDbService _db;   // database access

    public AccessController(MongoDbService db)
    {
        _db = db;
    }

    // The core logic: decide, save the log, return the log entry
    private async Task<AccessLog> Evaluate(string? rawUid)
    {
        // Normalize: "01 02 03 04" becomes "01020304"
        var uid = (rawUid ?? "").Replace(" ", "").ToUpper();

        // Look for a registered person with this card
        var person = await _db.People
            .Find(p => p.CardUid == uid)
            .FirstOrDefaultAsync();

        var log = new AccessLog { CardUid = uid, Timestamp = DateTime.Now };

        if (person == null)
        {
            // Card is not in the database
            log.PersonName = "Unknown";
            log.Granted = false;
            log.Reason = "Card not registered";
        }
        else if (!person.IsActive)
        {
            // Person exists but is blocked
            log.PersonName = person.FullName;
            log.Granted = false;
            log.Reason = "Person is blocked";
        }
        else
        {
            // Registered and active
            log.PersonName = person.FullName;
            log.Granted = true;
            log.Reason = "Card recognized";
        }

        await _db.AccessLogs.InsertOneAsync(log);  // save the attempt
        return log;
    }

    // GET /Access/Scan : empty scan form
    public IActionResult Scan()
    {
        return View();
    }

    // POST /Access/Scan : simulate a card scan from the page
    [HttpPost]
    public async Task<IActionResult> Scan(string uid)
    {
        var log = await Evaluate(uid);
        return View(log);   // show the result on the same page
    }

    // POST /Access/Check?uid=01020304 : used by the Arduino link later
    [HttpPost]
    public async Task<IActionResult> Check(string uid)
    {
        var log = await Evaluate(uid);
        // return a small JSON answer
        return Json(new { granted = log.Granted, name = log.PersonName, reason = log.Reason });
    }

    // GET /Access/Logs : the 50 most recent attempts
    public async Task<IActionResult> Logs()
    {
        var logs = await _db.AccessLogs
            .Find(_ => true)
            .SortByDescending(l => l.Timestamp)  // newest first
            .Limit(50)
            .ToListAsync();
        return View(logs);
    }
}