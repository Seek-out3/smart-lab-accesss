using LabAccess.Models;
using LabAccess.Services;
using Microsoft.AspNetCore.Mvc;
using MongoDB.Driver;

namespace LabAccess.Controllers;

public class PeopleController : Controller
{
    private readonly MongoDbService _db;   // database access

    // ASP.NET gives us the service automatically (dependency injection)
    public PeopleController(MongoDbService db)
    {
        _db = db;
    }

    // GET /People : list everyone
    public async Task<IActionResult> Index()
    {
        // Find(_ => true) means "all documents"
        var people = await _db.People.Find(_ => true).ToListAsync();
        return View(people);
    }

    // GET /People/Create : show the empty form
    public IActionResult Create()
    {
        return View();
    }

    // POST /People/Create : save the form
    [HttpPost]
    public async Task<IActionResult> Create(Person person)
    {
        // Normalize the card: "01 02 03 04" or "01 02 03 04" becomes "01020304"
        person.CardUid = (person.CardUid ?? "").Replace(" ", "").ToUpper();

        // Refuse a card that is already registered
        var exists = await _db.People
            .Find(p => p.CardUid == person.CardUid)
            .AnyAsync();
        if (exists)
        {
            ModelState.AddModelError("CardUid", "This card is already registered.");
        }

        // Show the form again if anything is invalid
        if (!ModelState.IsValid)
        {
            return View(person);
        }

        await _db.People.InsertOneAsync(person);  // save to MongoDB
        return RedirectToAction(nameof(Index));   // back to the list
    }
}