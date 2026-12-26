import SwiftUI
import EncoreViews17

// Exercise the public module from a separate iOS 17 compilation unit.
@main struct Views17Client: App {
    var body: some Scene {
        WindowGroup {
            ScrollView {
                let form = SwiftUI.Section("Account") { Text("Email"); Text("Name") }
                Group(sections: form) { (sections: EncoreViews17.SectionCollection) in
                    ForEach(sections) { section in
                        section.header
                        Group(encoreSubviews: section.content) { rows in
                            ForEach(rows) { $0 }
                        }
                    }
                }
            }
            .encoreScrollGeometry(for: CGFloat.self, of: { $0.contentOffset.y }) { _, _ in }
            .encoreScrollPhase { _, _ in }
        }
    }
}
