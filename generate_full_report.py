import zipfile
from xml.sax.saxutils import escape

OUTPUT = 'SmartHomeDeviceSimulator_FullReport.docx'

# Build document parts as (title, content) entries. Content may include newlines.
sections = []

# Cover
cover = [
    ('center', 'Smart Home Device Simulator', True, 24),
    ('center', 'Comprehensive Software Project Report', False, 14),
    ('center', 'Prepared from source code in the repository', False, 12),
]

# Chapter content: use concise HTML-like text with newlines for paragraphs
chapters = []

chapters.append(('Project Understanding Summary',
"""
Project name / purpose: C++ console Smart Home Device Simulator that models smart-home devices, rooms, automation, energy logging, and basic access control for teaching and demonstration purposes.

Primary artifacts: C++ sources and headers for core logic (main.cpp, SmartHome / device classes), plus a Python script that generates a DOCX report (generate_report_stdlib.py).

Key technical observations: OOP concepts (abstract base SmartDevice, concrete device subclasses, SmartAppliance intermediate class, Schedulable interface), aggregation/composition, a template method findDeviceByType<T>() in SmartHome, in-memory data (std::vector), no external persistence or network APIs, simple console-driven UI.

Missing from codebase: persistent database, web/mobile UI, automated tests, CI/CD, deployment manifests, external integrations beyond simulated connected services.
"""))

chapters.append(('Chapter 1: Introduction',
"""
Project Background:
The project implements a console-based Smart Home Device Simulator designed to model a realistic home automation environment for teaching and demonstration.

Problem Statement:
Provide an educational and maintainable codebase that exemplifies OOP design patterns applied to smart-home scenarios.

Objectives:
• Model smart home devices using OOP abstractions.
• Provide interactive device management, room grouping, and automation capabilities.

Scope of the Project:
The project provides an interactive CLI only; no persistent storage or network integrations.

Expected Outcomes:
A working C++ console application demonstrating device polymorphism, room grouping, automation, energy logging, and basic access control.
"""))

chapters.append(('Chapter 2: Project Analysis',
"""
Requirement Analysis:
Functional requirements are implemented across modules: authentication (UserAuthentication), device lifecycle (SmartHome + devices), room management (Room), automations (Automation), energy logs (EnergyLog).

Functional Requirements:
• Login/authentication with roles (UserAuthentication).
• CRUD-like device registration and reporting (SmartHome and SmartDevice subclasses).
• Room operations (Room::turnAllOff, assignment).
• Automation creation and evaluation (Automation::evaluateTrigger).

Non-Functional Requirements:
• Modularity via headers and source files.
• Simplicity: text-based CLI.
• Security: minimal (in-memory reversible hash).

User Requirements:
Primary users: students and instructors studying OOP.

Feasibility Analysis:
Feasible for education; not production-ready without recommended changes such as secure auth and persistent storage.
"""))

chapters.append(('Chapter 3: System Design',
"""
System Architecture:
Central aggregator: SmartHome which owns devices, rooms, automations, and energy logs.
Major classes: SmartDevice (abstract), SmartAppliance, SmartLight, Thermostat, SecurityCamera, SmartLock, SmartSpeaker, SmartHome, Room, Automation, EnergyLog, UserAuthentication.

Workflow Description:
Login -> Main Menu -> Device/Room/Automation operations -> Reports.

Database Design:
No persistent DB. In-memory vectors correspond to proposed tables: Devices, Rooms, RoomDevices, Automations, AutomationActions, EnergyLogs, UsageEntries.

ER Diagram Explanation:
Entities: Device, Room, Automation, EnergyLog. Relationships are described in the document.

Module Breakdown and User Flow:
Refer to Appendix for file mapping and typical user flow implemented in main.cpp.
"""))

chapters.append(('Chapter 4: Technology Stack',
"""
Frontend: Console (std::cin / std::cout) in C++.
Backend: C++ (single-process), no web server.
Database: None (proposal included).
Third-Party Integrations: None (simulated connected services strings only).
Development Tools: g++/MSVC; Python standard library for DOCX generation.
"""))

chapters.append(('Chapter 5: Implementation',
"""
Authentication System:
UserAuthentication uses a simple reversible hash (reverse + length). Roles are stored as strings and guest codes stored in-memory.

Main Features:
Device management, room grouping, automation rules, energy logs, voice command simulation (keyword routing in SmartSpeaker::processVoiceCommand).

Business Logic:
Automation executes actions as strings when condition/time matches. SmartHome owns and manages lifecycle of heap-allocated objects.

API Endpoints and Database Operations:
No network API; operations are in-memory manipulations on vectors.

State Management and Error Handling:
State stored in object fields; ownership: SmartHome deletes its owned pointers in destructor. Error handling is mostly message-based; no exceptions used.
"""))

chapters.append(('Chapter 6: User Interface and Experience',
"""
Design Philosophy:
Pedagogical, minimal, and explicit CLI for traceability.

UI Components:
Main menu and submenus implemented in main.cpp (printMainMenu, printDeviceMenu, etc.).

Accessibility:
Text-based UI is compatible with screen readers; no localization or themes implemented.
"""))

chapters.append(('Chapter 7: Testing and Validation',
"""
Testing Strategy:
No automated tests exist. Suggested unit and integration tests are listed (authentication, device CRUD, automation evaluation, energy logging).

Test Cases and Bug Fixes:
Suggested tests with expected outcomes. Notable potential bugs: inconsistent toggle behaviour (fixed in source) and raw pointer ownership risks.

Performance and Security Testing:
No formal tests in repo; security review identifies weak password hashing and lack of input sanitization.
"""))

chapters.append(('Chapter 8: Results and Discussion',
"""
Achievements:
Modular OOP simulator with device classes, automations, and energy logging. Auxiliary Python DOCX generator included.

Performance Analysis and Benefits:
Adequate for in-memory operations; useful as a teaching tool.
"""))

chapters.append(('Chapter 9: Challenges and Solutions',
"""
Technical Challenges:
Raw pointers and ownership, weak authentication, lack of persistence.

Solutions Implemented:
SmartDevice now includes power helpers (turnOn/turnOff) to ensure derived classes correctly toggle power state.
Recommendations: migrate to smart pointers and secure password hashing.
"""))

chapters.append(('Chapter 10: Future Enhancements',
"""
Recommended Improvements:
• Use smart pointers (unique_ptr/shared_ptr).  
• Add persistent storage (SQLite/Postgres).  
• Implement secure password hashing (bcrypt/argon2).  
• Add REST API and GUI.

Scalability Opportunities:
Event-driven automation engine, database indexing, concurrency handling.
"""))

chapters.append(('Chapter 11: Conclusion',
"""
Project Summary:
The project fulfills educational goals and demonstrates core OOP patterns. For production, the recommended improvements are essential.

Key Learnings and Final Evaluation:
Clear trade-offs between simplicity and production readiness. The codebase is a good base for teaching and extension.
"""))

# Appendix: Files
appendix = [
    'main.cpp', 'SmartHome.h', 'SmartHome.cpp', 'SmartDevice.h', 'SmartDevice.cpp',
    'SmartLight.h', 'SmartLight.cpp', 'Thermostat.h', 'Thermostat.cpp',
    'SecurityCamera.h', 'SecurityCamera.cpp', 'SmartLock.h', 'SmartLock.cpp',
    'SmartSpeaker.h', 'SmartSpeaker.cpp', 'Room.h', 'Room.cpp',
    'Automation.h', 'Automation.cpp', 'EnergyLog.h', 'EnergyLog.cpp',
    'UserAuthentication.h', 'UserAuthentication.cpp', 'generate_report_stdlib.py'
]

# Helpers to produce simple WordprocessingML

def make_paragraph(text, heading=False, center=False, bullet=False, size=None):
    text = escape(text)
    if bullet:
        return f'<w:p><w:pPr><w:pStyle w:val="ListParagraph"/><w:numPr><w:ilvl w:val="0"/><w:numId w:val="1"/></w:numPr></w:pPr><w:r><w:t>{text}</w:t></w:r></w:p>'
    ppr = ''
    if center:
        ppr = '<w:pPr><w:jc w:val="center"/></w:pPr>'
    rpr = ''
    if heading:
        rpr = '<w:rPr><w:b/></w:rPr>'
    return f'<w:p>{ppr}<w:r>{rpr}<w:t>{text}</w:t></w:r></w:p>'


def build_document_xml():
    body = []
    # Cover
    for align, text, bold, *rest in cover:
        heading = True if bold else False
        center = True
        body.append(make_paragraph(text, heading=heading, center=center))
    body.append('<w:p><w:br w:type="page"/></w:p>')

    # Chapters
    for title, content in chapters:
        body.append(make_paragraph(title, heading=True))
        for para in content.split('\n\n'):
            if para.strip().startswith('•'):
                for line in para.split('\n'):
                    if line.strip().startswith('•'):
                        body.append(make_paragraph(line.strip()[1:].strip(), bullet=True))
                    else:
                        body.append(make_paragraph(line))
            else:
                body.append(make_paragraph(para))
        body.append('<w:p><w:br w:type="page"/></w:p>')

    # Appendix
    body.append(make_paragraph('Appendix: Files', heading=True))
    for f in appendix:
        body.append(make_paragraph(f, bullet=True))

    return '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\n<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main"><w:body>' + ''.join(body) + '<w:sectPr><w:pgSz w:w="12240" w:h="15840"/></w:sectPr></w:body></w:document>'


def build_content_types():
    return '''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\n<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">\n    <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>\n    <Default Extension="xml" ContentType="application/xml"/>\n    <Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/>\n</Types>'''


def build_rels():
    return '''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\n<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">\n    <Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/>\n</Relationships>'''


with zipfile.ZipFile(OUTPUT, 'w', zipfile.ZIP_DEFLATED) as docx:
    docx.writestr('[Content_Types].xml', build_content_types())
    docx.writestr('_rels/.rels', build_rels())
    docx.writestr('word/document.xml', build_document_xml())

print(f'Created {OUTPUT}')
