#include "ui/components/List.h"

#include <algorithm>

namespace pocketops::ui {

    List::List(
        const Rect& bounds,
        int32_t itemHeight
    )
        : _bounds(bounds),
        _itemHeight(std::max<int32_t>(1, itemHeight))
    {
    }

    void List::setBounds(const Rect& bounds)
    {
        _bounds = bounds;

        ensureSelectionVisible();
    }

    const Rect& List::bounds() const
    {
        return _bounds;
    }

    void List::setItems(
        const ListItem* items,
        int32_t count
    )
    {
        _items = items;

        _count = items
            ? std::max<int32_t>(0, count)
            : 0;

        _selectedIndex = NoSelection;
        _pressedIndex = NoSelection;
        _scrollOffset = 0;

        for (int32_t i = 0; i < _count; ++i) {
            if (_items[i].isEnabled()) {
                _selectedIndex = i;
                break;
            }
        }

        ensureSelectionVisible();
    }

    int32_t List::count() const
    {
        return _count;
    }

    void List::setItemHeight(int32_t height)
    {
        _itemHeight = std::max<int32_t>(1, height);

        ensureSelectionVisible();
    }

    int32_t List::visibleCount() const
    {
        if (_bounds.isEmpty()) {
            return 0;
        }

        return _bounds.height / _itemHeight;
    }

    int32_t List::scrollOffset() const
    {
        return _scrollOffset;
    }

    int32_t List::selectedIndex() const
    {
        return _selectedIndex;
    }

    const ListItem* List::selectedItem() const
    {
        if (
            !_items ||
            _selectedIndex < 0 ||
            _selectedIndex >= _count
        ) {
            return nullptr;
        }

        return &_items[_selectedIndex];
    }

    bool List::setSelectedIndex(int32_t index)
    {
        if (
            index < 0 ||
            index >= _count ||
            !_items[index].isEnabled()
        ) {
            return false;
        }

        if (_selectedIndex == index) {
            return false;
        }

        _selectedIndex = index;
        _pressedIndex = NoSelection;

        ensureSelectionVisible();

        return true;
    }

    bool List::moveUp()
    {
        return moveSelection(-1);
    }

    bool List::moveDown()
    {
        return moveSelection(1);
    }

    bool List::moveSelection(int32_t direction)
    {
        if (_count == 0) {
            return false;
        }

        int32_t index = _selectedIndex;

        if (index == NoSelection) {
            index = direction > 0 ? -1 : _count;
        }

        for (int32_t i = 0; i < _count; ++i) {
            index += direction;

            if (index < 0) {
                if (!_wrapNavigation) {
                    return false;
                }

                index = _count - 1;
            }

            if (index >= _count) {
                if (!_wrapNavigation) {
                    return false;
                }

                index = 0;
            }

            if (_items[index].isEnabled()) {
                return setSelectedIndex(index);
            }
        }

        return false;
    }

    void List::ensureSelectionVisible()
    {
        const int32_t visible = visibleCount();

        if (visible <= 0 || _count == 0) {
            _scrollOffset = 0;
            return;
        }

        if (_selectedIndex != NoSelection) {
            if (_selectedIndex < _scrollOffset) {
                _scrollOffset = _selectedIndex;
            }

            if (
                _selectedIndex >=
                _scrollOffset + visible
            ) {
                _scrollOffset =
                    _selectedIndex - visible + 1;
            }
        }

        const int32_t maxOffset = std::max<int32_t>(
            0,
            _count - visible
        );

        _scrollOffset = std::clamp(
            _scrollOffset,
            int32_t{0},
            maxOffset
        );
    }

    void List::setWrapNavigation(bool enabled)
    {
        _wrapNavigation = enabled;
    }

    void List::setScrollbarVisible(bool visible)
    {
        _scrollbarVisible = visible;
    }

    void List::setFocused(bool focused)
    {
        _focused = focused;

        if (!_focused) {
            _pressedIndex = NoSelection;
        }
    }

    bool List::isFocused() const
    {
        return _focused;
    }

    ListEvent List::handleEvent(
        const input::KeyEvent& event
    )
    {
        using namespace pocketops::input;
        using pocketops::hal::KeyAction;

        if (!_focused) {
            return ListEvent::None;
        }

        if (
            event.action == KeyAction::Pressed ||
            event.action == KeyAction::Repeat
        ) {
            if (event.key == Key::Up) {
                return moveUp()
                    ? ListEvent::SelectionChanged
                    : ListEvent::None;
            }

            if (event.key == Key::Down) {
                return moveDown()
                    ? ListEvent::SelectionChanged
                    : ListEvent::None;
            }
        }

        if (event.key != Key::Enter) {
            return ListEvent::None;
        }

        if (event.action == KeyAction::Pressed) {
            const auto* item = selectedItem();

            if (
                event.modifiers == modifier::None &&
                item &&
                item->isEnabled()
            ) {
                _pressedIndex = _selectedIndex;
            }

            return ListEvent::None;
        }

        if (event.action == KeyAction::Released) {
            const auto* item = selectedItem();

            const bool activated =
                _pressedIndex != NoSelection &&
                _pressedIndex == _selectedIndex &&
                item &&
                item->isEnabled();

            _pressedIndex = NoSelection;

            return activated
                ? ListEvent::Activated
                : ListEvent::None;
        }

        return ListEvent::None;
    }

    void List::render(Renderer& renderer) const
    {
        if (_bounds.isEmpty()) {
            return;
        }

        renderer.fillRect(
            _bounds,
            theme::Background
        );

        const int32_t visible = visibleCount();

        if (visible <= 0 || _count == 0) {
            return;
        }

        const bool showScrollbar =
            _scrollbarVisible &&
            _count > visible &&
            _bounds.width > 6;

        const int32_t rowWidth =
            _bounds.width - (showScrollbar ? 6 : 0);

        const int32_t rows = std::min(
            visible,
            _count - _scrollOffset
        );

        for (int32_t i = 0; i < rows; ++i) {
            const int32_t index =
                _scrollOffset + i;

            const Rect row{
                _bounds.x,
                _bounds.y + i * _itemHeight,
                rowWidth,
                _itemHeight
            };

            _items[index].render(
                renderer,
                row,
                _focused && index == _selectedIndex
            );
        }

        if (showScrollbar) {
            renderScrollbar(renderer);
        }
    }

    void List::renderScrollbar(
        Renderer& renderer
    ) const
    {
        const int32_t visible = visibleCount();

        if (visible <= 0 || _count <= visible) {
            return;
        }

        const Rect track{
            _bounds.right() - 3,
            _bounds.y,
            3,
            visible * _itemHeight
        };

        renderer.fillRect(track, theme::Surface);

        const int32_t thumbHeight = std::min(
            track.height,
            std::max<int32_t>(
                4,
                static_cast<int32_t>(
                    static_cast<int64_t>(track.height)
                    * visible / _count
                )
            )
        );

        const int32_t maxOffset =
            _count - visible;

        const int32_t travel =
            track.height - thumbHeight;

        const int32_t thumbOffset =
            static_cast<int32_t>(
                static_cast<int64_t>(travel)
                * _scrollOffset / maxOffset
            );

        const Rect thumb{
            track.x,
            track.y + thumbOffset,
            track.width,
            thumbHeight
        };

        renderer.fillRect(
            thumb,
            theme::TextMuted
        );
    }

}