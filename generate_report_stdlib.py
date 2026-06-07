import zipfile
from xml.sax.saxutils import escape

OUTPUT = 'SmartHomeDeviceSimulator_Report.docx'

cover_text = [
    ('center', 'University of Engineering and Technology (UET), Lahore', True),
    ('center', 'Department of Computer Science', True),
    ('center', 'UET Lahore Logo', True),
    ('center', '\nSmart Home Device Simulator', True, 20),
    ('center', 'Object Oriented Programming', False, 14),
    ('center', 'Teacher: Shanfa Irum', False, 12),
    ('center', 'Submitters:\nFahad Ullah (2025-CS-686)\nArsalan (2025-CS-702)\nAli Hassan (2025-CS-678)\nUmar Shahbaz (2025-CS-713)', False, 12),
]

sections = [
    ('Abstract', 'This project presents a C++ based Smart Home Device Simulator that models a modern smart home environment using object-oriented programming principles. The system supports device management, room management, automation rules, energy usage logging, and basic security control. It demonstrates abstraction, inheritance, polymorphism, encapsulation, aggregation, composition, and template programming. The simulator offers an interactive console interface that can be directly extended for further research and development.'),
    ('Introduction', 'Contemporary homes increasingly rely on interconnected smart devices for comfort, security, and efficiency. However, building a coherent software platform that integrates diverse devices while managing automation, energy monitoring, and access control remains challenging. This project addresses the problem by simulating a smart home ecosystem with reusable object-oriented design, enabling users to manage multiple device types through a unified interface.'),
    ('Objectives of the System', '• Model smart home devices using OOP concepts.\n• Provide device registration, status monitoring, and reporting.\n• Support room-based organization for devices.\n• Implement automation rules with trigger conditions.\n• Track energy usage through logs and dashboards.\n• Demonstrate security and access control features.\n• Create a maintainable C++ software structure suitable for extension.'),
    ('Literature Review / Background', 'Smart home systems are built on the integration of heterogeneous devices, automation logic, and user interaction. In academia, object-oriented programming is often used to simulate such systems because it naturally models entities like devices, rooms, and rules. Prior work typically uses abstract device hierarchies, aggregation between home and components, rule-based automation, and energy tracking for sustainability. This project aligns with those paradigms while offering a complete C++ console simulator.'),
    ('System Overview', 'The Smart Home Device Simulator is a console-based application written in C++. It simulates a smart home by enabling users to authenticate, manage smart devices, assign devices to rooms, create and execute automation rules, monitor energy usage, and review overall home status. The system supports device management, room management, automation, energy monitoring, and access control in a unified application.'),
    ('Key Features', '• User Authentication.\n• Device Management: SmartLight, Thermostat, SecurityCamera, SmartLock, SmartSpeaker.\n• Room Management with device grouping.\n• Automation Rules with triggers and actions.\n• Energy Logging and reporting.\n• Home summary display.\n• Interactive menu-driven console interface.'),
    ('Methodology', 'Development approach: Requirements analysis based on smart home scenarios. Object-oriented analysis and design. Modular implementation using separate header/source files. Use of class inheritance and virtual methods. Incremental building and testing. Console-based interaction for quick validation. Tools and technologies used: C++, Object-Oriented Programming concepts, Standard Template Library (STL), Visual Studio / Code::Blocks / g++, Modular source organization (*.h and *.cpp files).'),
    ('System Design', 'The system design includes UML-style models. Use Case Diagram: Actors: User, Smart Home System. Primary use cases: Login, Manage Devices, Manage Rooms, Add Automation, View Energy Dashboard, Generate Reports, View Home Summary. Class Diagram: Major classes: SmartDevice, SmartLight, Thermostat, SecurityCamera, SmartLock, SmartSpeaker, SmartHome, Room, Automation, EnergyLog, UserAuthentication. Relationships: SmartHome aggregates rooms, automations, devices, and energy logs. Room aggregates devices. Automation composes action lists and triggers. Device subclasses inherit from SmartDevice. Sequence Diagram: Scenario: Add Device and Run Automation. User logs in, selects device management, creates a device, registers it with SmartHome, then creates an automation rule and activates it. SmartHome evaluates automation triggers and executes actions.'),
    ('Implementation Details', 'Core class design: SmartDevice encapsulates common device attributes and declares pure virtual methods. SmartLight, Thermostat, SecurityCamera, SmartLock, and SmartSpeaker inherit from SmartDevice and implement device-specific behavior. SmartHome maintains collections of rooms, automations, devices, and energy logs. Room groups devices by location. Automation stores trigger condition and actions. EnergyLog tracks per-device energy consumption. Example C++ code: class SmartDevice { public: virtual void toggle() = 0; virtual void getStatus() const = 0; virtual void generateReport() const = 0; }; template<typename T> T* findDeviceByType(string deviceID) const { for(SmartDevice *d : allDevices) { if(d->getDeviceID() == deviceID) { T* typed = dynamic_cast<T*>(d); if(typed != nullptr) return typed; } } return nullptr; } void Automation::evaluateTrigger(string currentCondition, string currentTime) { if(isActive && triggerCondition == currentCondition && triggerTime == currentTime) { for(const string &action : actionList) { cout << "Executing: " << action << endl; } } } Design principles demonstrated: Abstraction, Inheritance, Polymorphism, Encapsulation, Aggregation, Composition.'),
    ('Results / Output', 'Expected behavior: Successful login with predefined credentials. Display of the main menu with device, room, automation, energy, and security options. Ability to add or remove devices. Ability to list all devices and view status. Execution of automation rules. Energy report generation. Sample output: +-------------------------------------------------------+ |                    MAIN MENU                          | +-------------------------------------------------------+ |  1. Device Management                                 | |  2. Room Management                                   | |  3. Automation Rules                                  | |  4. Energy Monitoring                                 | |  5. Security & Access Control                         | |  6. Voice Command Simulation                          | |  7. Guest Access Management                           | |  8. Home Summary                                      | |  9. Logout                                            | +-------------------------------------------------------+ Enter choice.'),
    ('Conclusion', 'The Smart Home Device Simulator successfully demonstrates the use of object-oriented programming for a smart home environment. It achieves a modular and maintainable architecture that supports device abstraction, room grouping, rule-based automation, and energy tracking. The project fulfills the course requirements by applying C++ OOP concepts in a realistic simulation.'),
    ('Future Work', 'Possible improvements include: Add graphical user interface (GUI). Introduce actual sensor simulation and real-time scheduling. Support persistent data storage using files or databases. Add networked device communication. Extend mobile or web-based remote control. Implement advanced security features such as biometric access. Add multi-user roles with permissions.'),
    ('References', '• Bjarne Stroustrup, The C++ Programming Language, 4th Edition, Addison-Wesley, 2013. • Scott Meyers, Effective C++, 3rd Edition, O’Reilly Media, 2005. • Michael J. Pont, Embedded C, Addison-Wesley, 2012. • Oracle, “Object-Oriented Programming Concepts”, Oracle Documentation. • IEEE Citation Style Guide, “How to Cite References in Academic Papers”.')
]

appendix_files = [
    'main.cpp', 'SmartHome.h', 'SmartHome.cpp', 'SmartDevice.h', 'SmartDevice.cpp',
    'SmartLight.h', 'SmartLight.cpp', 'Thermostat.h', 'Thermostat.cpp',
    'SecurityCamera.h', 'SecurityCamera.cpp', 'SmartLock.h', 'SmartLock.cpp',
    'SmartSpeaker.h', 'SmartSpeaker.cpp', 'Room.h', 'Room.cpp',
    'Automation.h', 'Automation.cpp', 'EnergyLog.h', 'EnergyLog.cpp',
    'UserAuthentication.h', 'UserAuthentication.cpp'
]


def make_paragraph(text, heading=False, center=False, bullet=False):
    text = escape(text)
    lines = text.split('\n')
    if bullet:
        parts = []
        for line in lines:
            content = f'<w:p><w:pPr><w:pStyle w:val="ListParagraph"/><w:numPr><w:ilvl w:val="0"/><w:numId w:val="1"/></w:numPr></w:pPr><w:r><w:t>{line}</w:t></w:r></w:p>'
            parts.append(content)
        return ''.join(parts)
    if len(lines) == 1:
        return f'<w:p>{"<w:pPr><w:jc w:val=\"center\"/></w:pPr>" if center else ""}<w:r><w:rPr>{"<w:b/>" if heading else ""}</w:rPr><w:t>{text}</w:t></w:r></w:p>'
    result = []
    for line in lines:
        result.append(f'<w:p>{"<w:pPr><w:jc w:val=\"center\"/></w:pPr>" if center else ""}<w:r><w:t>{line}</w:t></w:r></w:p>')
    return ''.join(result)


def build_document_xml():
    body = []
    for align, text, bold, *rest in cover_text:
        heading = True if bold else False
        center = align == 'center'
        body.append(make_paragraph(text, heading=heading, center=center))
    body.append('<w:p><w:br w:type="page"/></w:p>')
    for title, text in sections:
        body.append(make_paragraph(title, heading=True))
        for line in text.split('\n'):
            if line.startswith('• '):
                body.append(make_paragraph(line[2:], bullet=True))
            else:
                body.append(make_paragraph(line))
        body.append('<w:p/>')
    body.append(make_paragraph('Appendix A: Project File Structure', heading=True))
    for filename in appendix_files:
        body.append(make_paragraph(filename, bullet=True))
    return f'<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\n<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main"><w:body>{"".join(body)}<w:sectPr><w:pgSz w:w="12240" w:h="15840"/></w:sectPr></w:body></w:document>'


def build_content_types():
    return '''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
    <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>
    <Default Extension="xml" ContentType="application/xml"/>
    <Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/>
</Types>'''


def build_rels():
    return '''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
    <Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/>
</Relationships>'''


with zipfile.ZipFile(OUTPUT, 'w', zipfile.ZIP_DEFLATED) as docx:
    docx.writestr('[Content_Types].xml', build_content_types())
    docx.writestr('_rels/.rels', build_rels())
    docx.writestr('word/document.xml', build_document_xml())

print(f'Created {OUTPUT}')
